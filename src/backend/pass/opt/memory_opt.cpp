#include "pass/opt/memory_opt.h"

#include "codegen/schedule.h"
#include "ir/function.h"
#include "ir/node.h"
#include "target/target.h"

namespace rat {
	Node*
	MemoryOptPass::effectiveDef(const AliasAnalysis& aa, Node* mem, Node* addr, U32 size, U32& hops) {
		for(hops = 0; hops < kMaxStoreWalk; ++hops) {
			StoreNode* s = dyn_cast<StoreNode>(mem);
			if(!s)
				break;
			if(aa.alias(addr, size, s->getPointer(), aa.getAccessSize(s)) != AliasResult::NoAlias)
				break;
			mem = s->getMemory();
		}
		return mem;
	}

	// two loads of one bucket share an effective def, so the distance back to it
	// is their order inside a block
	B32 MemoryOptPass::precedes(const LoadNode* a, const LoadNode* b) const {
		U32 ha = chainHops[a->getId()], hb = chainHops[b->getId()];
		if(ha != hb)
			return ha < hb;
		return a->getId() < b->getId(); // same hops, either may represent
	}

	// anchors, not placement, a hoisted load still dies with its branch
	B32 MemoryOptPass::dominates(const Schedule& sched, LoadNode* a, LoadNode* b) const {
		I32 ba = sched.anchorBlock(a->getControl()), bb = sched.anchorBlock(b->getControl());
		if(ba < 0 || bb < 0)
			return false;
		if(ba == bb)
			return precedes(a, b); // same block, no aliasing store between
		return sched.dominates(ba, bb);
	}

	// dominators first, then by precedes
	B32 MemoryOptPass::DomOrder::operator()(const LoadNode* a, const LoadNode* b) const {
		I32 da = depth(a), db = depth(b);
		if(da != db)
			return da < db;
		return pass.precedes(a, b);
	}

	// dominator tree depth of the load's anchor block, -1 when it has none
	I32 MemoryOptPass::DomOrder::depth(const LoadNode* l) const {
		I32 block = sched.anchorBlock(l->getControl());
		return block < 0 ? -1 : sched.block(block).domDepth;
	}

	B32 MemoryOptPass::forwardable(const AliasAnalysis& aa, StoreNode* s, LoadNode* l, U32 size) {
		return aa.getAccessSize(s) == size && s->getValue()->getType() == l->getType();
	}

	U32 MemoryOptPass::forwardStores(const AliasAnalysis& aa) {
		U32 removed = 0;
		for(LoadNode* l : loads) {
			if(!l->hasUsers())
				continue;
			U32 sz = aa.getAccessSize(l);
			StoreNode* s = dyn_cast<StoreNode>(defs[l->getId()]);
			if(!s)
				continue;
			AliasResult r = aa.alias(l->getPointer(), sz, s->getPointer(), aa.getAccessSize(s));
			if(r == AliasResult::MustAlias && forwardable(aa, s, l, sz)) {
				l->replaceAllUsesWith(s->getValue());
				++removed;
			}
		}
		return removed;
	}

	U32 MemoryOptPass::cseLoads(Function& fn, const AliasAnalysis& aa) {
		buckets.clear();
		for(LoadNode* l : loads) {
			if(!l->hasUsers())
				continue;
			U32 size = aa.getAccessSize(l);
			if(!size)
				continue; // unknown size, not provably CSE
			Addr addr = aa.addr(l->getPointer());
			BucketKey key{defs[l->getId()], l->getType(), addr.group, addr.offset, size};
			buckets[key].push_back(l);
		}
		B32 anyPair = false;
		for(auto& [bucketKey, group] : buckets)
			anyPair |= group.size() >= 2;
		if(!anyPair)
			return 0; // nothing to CSE, skip the schedule

		Schedule sched(fn, false);
		U32 removed = 0;
		for(auto& [bucketKey, group] : buckets) {
			if(group.size() < 2)
				continue;
			std::sort(group.begin(), group.end(), DomOrder{*this, sched});
			for(U32 i = 0, e = (U32)group.size(); i < e; ++i) {
				LoadNode* b = group[i];
				if(!b->hasUsers())
					continue;
				for(U32 j = 0; j < i; ++j) {
					LoadNode* a = group[j];
					if(a->hasUsers() && dominates(sched, a, b)) {
						b->replaceAllUsesWith(a);
						++removed;
						break;
					}
				}
			}
		}
		return removed;
	}

	MemoryOptPass::ChainScan
	MemoryOptPass::scanPhiSide(const AliasAnalysis& aa, PhiNode* m, U32 side, LoadNode* l) {
		ChainScan scan{nullptr, false, false};
		U32 size = aa.getAccessSize(l);
		Node* mem = m->getValue(side);
		for(U32 steps = 0;; ++steps) {
			if(mem == m) {
				scan.loops = true;
				return scan;
			}
			StoreNode* s = dyn_cast<StoreNode>(mem);
			if(!s)
				return scan;
			if(steps >= kMaxStoreWalk) {
				scan.clobbered = true;
				return scan;
			}
			// stores older than the found one are overwritten
			if(!scan.store) {
				AliasResult r = aa.alias(l->getPointer(), size, s->getPointer(), aa.getAccessSize(s));
				if(r == AliasResult::MustAlias && forwardable(aa, s, l, size))
					scan.store = s;
				else if(r != AliasResult::NoAlias)
					scan.clobbered = true;
			}
			mem = s->getMemory();
		}
	}

	B32 MemoryOptPass::loopInvariant(const AliasAnalysis& aa, PhiNode* m, U32 back, LoadNode* l) {
		Addr addr = aa.addr(l->getPointer());
		if(!(isa<GlobalNode>(addr.base) || isa<AllocNode>(addr.base)))
			return false;
		for(Node* mem = m->getValue(back); mem != m; mem = cast<StoreNode>(mem)->getMemory())
			if(aa.addr(cast<StoreNode>(mem)->getPointer()).object == addr.object)
				return false; // any store to the object counts, so all its loads keep one state
		return true;
	}

	// a load whose def is a loop memory phi reads either the value stored on
	// the previous iteration or the last store before the loop, forward both
	// through a data phi and the load (not the store) becomes dead
	U32 MemoryOptPass::forwardLoopCarried(Function& fn, const AliasAnalysis& aa) {
		U32 removed = 0;
		for(LoadNode* l : loads) {
			if(!l->hasUsers())
				continue;
			PhiNode* m = dyn_cast<PhiNode>(defs[l->getId()]);
			B32 twoArmMemoryPhi = m && m->getType()->isMemory() && m->getValueCount() == 2;
			if(!twoArmMemoryPhi || !m->getRegion()->isLoopHeader())
				continue;
			ChainScan a = scanPhiSide(aa, m, 0, l);
			ChainScan b = scanPhiSide(aa, m, 1, l);
			if(a.loops == b.loops) // need exactly one backedge
				continue;
			const ChainScan& entry = a.loops ? b : a;
			const ChainScan& back = a.loops ? a : b;
			U32 backIdx = a.loops ? 0 : 1;
			if(!back.clobbered && !back.store && !entry.store && loopInvariant(aa, m, backIdx, l)) {
				l->setInput(1, m->getValue(1 - backIdx));
				++removed;
				continue;
			}
			if(entry.clobbered || back.clobbered || !entry.store)
				continue;
			Node* init = entry.store->getValue();
			Node* replacement = init;
			if(back.store && back.store->getValue() != l) {
				List<Node*> values{init, init};
				values[backIdx] = back.store->getValue();
				replacement = fn.phi(l->getType(), m->getRegion(), values);
			}
			l->replaceAllUsesWith(replacement);
			++removed;
		}
		return removed;
	}

	U32 MemoryOptPass::runOnFunction(Function& fn, const TargetInfo& target) {
		fn.eliminateDeadNodes();
		AliasAnalysis aa(target.getPointerSizeInBytes(), 0, fn.idBound());

		loads.clear();
		for(Node* n : fn)
			if(LoadNode* l = dyn_cast<LoadNode>(n); l && !l->isVolatile())
				loads.push_back(l);
		defs.assign(fn.idBound(), nullptr);
		chainHops.assign(fn.idBound(), 0);
		for(LoadNode* l : loads) {
			if(!l->hasUsers())
				continue;
			U32 id = l->getId();
			U32 size = aa.getAccessSize(l);
			defs[id] = effectiveDef(aa, l->getMemory(), l->getPointer(), size, chainHops[id]);
		}

		U32 removed = forwardStores(aa);
		removed += cseLoads(fn, aa);
		removed += forwardLoopCarried(fn, aa);
		if(removed)
			fn.eliminateDeadNodes();
		return removed;
	}
} // namespace rat
