#include "pass/opt/sroa.h"

#include "analysis/address.h"
#include "ir/debug_info.h"
#include "ir/function.h"
#include "ir/node.h"
#include "ir/type.h"
#include "target/target.h"

namespace rat {
	namespace detail {
		Node* effectOf(Node* mem) {
			ProjNode* proj = dyn_cast<ProjNode>(mem);
			return proj ? proj->getProducer() : mem;
		}

		Node* effectBefore(Node* mem) {
			Node* effect = effectOf(mem);
			B32 madeByEffect = isa<StoreNode>(effect) || isa<CallNode>(effect) || isa<AsmNode>(effect);
			return madeByEffect ? effect : nullptr;
		}

		Node* trivialPhiValue(PhiNode* phi) {
			Node* same = nullptr;
			for(U32 i = 0, e = phi->getValueCount(); i < e; ++i) {
				Node* value = phi->getValue(i);
				if(value == phi || value == same) continue;
				if(same) return nullptr;
				same = value;
			}
			return same;
		}

		B32 onlyBitcastTo(const Node* n, const Type* type) {
			for(Node* user : n->getUsers())
				if(user->getOpcode() != Opcode::Bitcast || user->getType() != type) return false;
			return true;
		}

		const DebugType* scalarOf(const DebugType* type) {
			using Kind = DebugType::Kind;
			while(type && (type->kind == Kind::Typedef || type->kind == Kind::Const ||
										 type->kind == Kind::Volatile))
				type = type->elem;
			B32 scalar = type && type->kind != Kind::ComplexFloat &&
									 (type->kind <= Kind::Pointer || type->kind == Kind::Enum);
			return scalar ? type : nullptr;
		}
	} // namespace detail

	void SroaPass::collectSlots(Function& fn) {
		slots.clear();
		slices.clear();
		phiOf.clear();
		for(Node* n : fn)
			if(AllocNode* alloc = dyn_cast<AllocNode>(n)) slots.emplace_back().alloc = alloc;
		if(slots.empty()) return;
		accessOf.assign(fn.idBound(), {});
		for(U32 slot = 0; slot < slots.size(); ++slot) {
			Slot& candidate = slots[slot];
			accessOf[candidate.alloc->getId()].slot = slot;
			candidate.rejected = !collectUses(candidate.alloc, 0, slot, 0) ||
													 candidate.loads.size() + candidate.stores.size() > kMaxAccesses;
			if(!candidate.rejected) candidate.rejected = !slicesFit(slot); // records the slices
		}
	}

	// non-volatile loads and stores at constant offsets of the address, false when it escapes
	B32 SroaPass::collectUses(Node* ptr, I64 offset, U32 slot, U32 depth) {
		if(depth > detail::kMaxPtrHops) return false;
		NodeSpan users = ptr->getUsers();
		for(U32 k = 0; k < users.size(); ++k) {
			Node* user = users[k];
			U32 operand = ptr->getUserSlot(k);
			Opcode op = user->getOpcode();
			if((op == Opcode::Add || op == Opcode::Sub) && operand == 0) {
				ConstantNode* constant = dyn_cast<ConstantNode>(user->getInput(1));
				if(!constant || !constant->getType()->isInt(8 * ptrBytes)) return false;
				I64 step = constant->getValue();
				if(op == Opcode::Sub) step = detail::wrapMul(-1, step);
				if(!collectUses(user, detail::wrapAdd(offset, step), slot, depth + 1)) return false;
				continue;
			}
			LoadNode* load = dyn_cast<LoadNode>(user);
			StoreNode* store = dyn_cast<StoreNode>(user);
			if((!load && !store) || operand != 2 || user->hasFlag(NodeFlag::Volatile)) return false;
			Type* type = load ? load->getType() : store->getValue()->getType();
			if(!accessFits(type, offset, slot)) return false;
			accessOf[user->getId()] = {slot, offset, type->byteSize(ptrBytes)};
			if(load) slots[slot].loads.push_back(load);
			if(store) slots[slot].stores.push_back(store);
		}
		return true;
	}

	// inside the slot and no x87 value, not all of its bytes are value bits
	B32 SroaPass::accessFits(const Type* type, I64 offset, U32 slot) const {
		I64 size = type->byteSize(ptrBytes);
		I64 slotSize = slots[slot].alloc->getAllocType()->byteSize(ptrBytes);
		B32 x87 = type->isFloat() && type->getFloatWidth() > 64;
		return size && !x87 && offset >= 0 && offset <= slotSize - size;
	}

	// false when type has no bitcast to the slice type, a float type wins so the value stays in sse
	B32 SroaPass::joinType(Slice& slice, Type* type) {
		if(slice.type != type && !bitcastable(slice.type, type, ptrBytes)) return false;
		if(type->isFloat() && !slice.type->isFloat()) slice.type = type;
		return true;
	}

	// every store writes all of a slice or none of it
	B32 SroaPass::slicesFit(U32 slot) {
		Slot& candidate = slots[slot];
		candidate.sliceBegin = (U32)slices.size();
		for(LoadNode* load : candidate.loads) {
			U32 slice = sliceOf(slot, load);
			accessOf[load->getId()].slice = slice;
			if(!joinType(slices[slice], load->getType())) return false;
		}
		candidate.sliceEnd = (U32)slices.size();
		for(StoreNode* store : candidate.stores)
			if(!storeFits(slot, store)) return false;
		return true;
	}

	// the slice of the load range, a new one when no load read it before
	U32 SroaPass::sliceOf(U32 slot, LoadNode* load) {
		const Access& access = accessOf[load->getId()];
		for(U32 slice = slots[slot].sliceBegin; slice < slices.size(); ++slice)
			if(slices[slice].offset == access.offset && slices[slice].size == access.size) return slice;
		slices.push_back({slot, access.offset, access.size, load->getType()});
		return (U32)slices.size() - 1;
	}

	B32 SroaPass::storeFits(U32 slot, StoreNode* store) {
		const Access& access = accessOf[store->getId()];
		const Slot& candidate = slots[slot];
		Type* type = store->getValue()->getType();
		for(U32 i = candidate.sliceBegin; i < candidate.sliceEnd; ++i) {
			Slice& slice = slices[i];
			B32 apart =
					access.offset + access.size <= slice.offset || slice.offset + slice.size <= access.offset;
			if(apart) continue;
			B32 same = slice.offset == access.offset && slice.size == access.size;
			if(!same || !joinType(slice, type)) return false;
		}
		return true;
	}

	// the value each load of the slot reads
	// only new nodes are made, so the slot can still be rejected
	void SroaPass::resolve(Function& fn, U32 slot) {
		Slot& candidate = slots[slot];
		for(LoadNode* load : candidate.loads) {
			U32 slice = accessOf[load->getId()].slice;
			Node* value = valueAt(fn, load->getMemory(), slice, 0);
			if(!value) { // a rejected slot keeps its loads
				candidate.rejected = true;
				for(LoadNode* other : candidate.loads) accessOf[other->getId()].value = nullptr;
				return;
			}
			accessOf[load->getId()].value = coerce(fn, value, load->getType(), slot);
		}
	}

	// walk back to the store of the slice, the slot does not escape, so calls do not write it
	Node* SroaPass::valueAt(Function& fn, Node* mem, U32 sliceIndex, U32 depth) {
		const Slice& slice = slices[sliceIndex];
		for(U32 hops = 0; mem && hops < kMaxWalk; ++hops) {
			if(StoreNode* store = dyn_cast<StoreNode>(mem)) {
				const Access& access = accessOf[store->getId()];
				if(access.slot == slice.slot && access.offset == slice.offset) return store->getValue();
			}
			if(PhiNode* phi = dyn_cast<PhiNode>(mem)) return phiValue(fn, phi, sliceIndex, depth);
			Node* effect = detail::effectOf(mem);
			// a read before any store is indeterminate, zero will do
			if(isa<StartNode>(effect)) return slice.type->isVec() ? nullptr : fn.constInt(slice.type, 0);
			mem = memoryInput(effect);
		}
		return nullptr;
	}

	// the value at a memory phi, a data phi only when its inputs differ or a loop reaches it again
	Node* SroaPass::phiValue(Function& fn, PhiNode* memPhi, U32 sliceIndex, U32 depth) {
		U64 key = (U64)memPhi->getId() << 32 | sliceIndex;
		if(auto it = phiOf.find(key); it != phiOf.end()) { // null while its inputs are walked
			if(!it->second) it->second = makePhi(fn, memPhi, sliceIndex);
			return it->second;
		}
		if(depth >= kMaxPhiDepth) return nullptr;
		phiOf[key] = nullptr;
		List<Node*> values;
		B32 allSame = true;
		for(U32 i = 0, e = memPhi->getValueCount(); i < e; ++i) {
			Node* value = valueAt(fn, memPhi->getValue(i), sliceIndex, depth + 1);
			if(!value) return nullptr;
			values.push_back(value);
			allSame &= value == values[0];
		}
		const Slice& slice = slices[sliceIndex];
		Node* phi = phiOf[key];
		if(!phi && allSame) {
			slots[slice.slot].merges.push_back({memPhi, values[0]});
			return phiOf[key] = values[0];
		}
		if(!phi) phi = phiOf[key] = makePhi(fn, memPhi, sliceIndex);
		for(U32 i = 0; i < values.size(); ++i)
			phi->setInput(1 + i, coerce(fn, values[i], slice.type, slice.slot));
		return phi;
	}

	// a data phi at the memory phi, its inputs come later
	PhiNode* SroaPass::makePhi(Function& fn, PhiNode* memPhi, U32 sliceIndex) {
		const Slice& slice = slices[sliceIndex];
		List<Node*> placeholders(memPhi->getValueCount(), nullptr);
		PhiNode* phi = fn.phi(slice.type, memPhi->getRegion(), placeholders);
		phi->setLoc(memPhi->getLoc());
		slots[slice.slot].phis.push_back(phi);
		return phi;
	}

	Node* SroaPass::coerce(Function& fn, Node* value, Type* type, U32 slot) {
		if(value->getType() == type) return value;
		Node* cast = fn.convert(Opcode::Bitcast, value, type);
		cast->setLoc(value->getLoc());
		slots[slot].bitcasts.push_back(cast);
		return cast;
	}

	// a replaced load can stand for another, follow it to the value
	Node* SroaPass::finalValue(Node* value) const {
		while(isa<LoadNode>(value) && accessOf[value->getId()].value)
			value = accessOf[value->getId()].value;
		return value;
	}

	void SroaPass::removeStore(Function& fn, StoreNode* store) {
		for(PhiNode* phi : usersOfType<PhiNode>(store)) phiWork.push_back(phi); // may turn trivial
		if(DebugBody* dbg = fn.getDebug()) // bindings after the store hold after the effect before it
			dbg->retarget(store, detail::effectBefore(store->getMemory()));
		store->replaceAllUsesWith(store->getMemory());
		store->clearInputs();
	}

	// a phi of one value besides itself is that value, its phi users may become trivial too
	void SroaPass::removeTrivialPhis() {
		for(const Slot& candidate : slots)
			for(PhiNode* phi : candidate.phis) {
				if(candidate.rejected)
					phi->clearInputs(); // it may hold a loop of its own
				else
					phiWork.push_back(phi);
			}
		while(!phiWork.empty()) {
			PhiNode* phi = phiWork.back();
			phiWork.pop_back();
			Node* same = phi->getInputCount() ? detail::trivialPhiValue(phi) : nullptr;
			if(!same) continue;
			List<PhiNode*> phiUsers = usersOfType<PhiNode>(phi);
			phi->replaceAllUsesWith(same);
			phi->clearInputs();
			for(PhiNode* user : phiUsers)
				if(user != phi) phiWork.push_back(user);
		}
	}

	// a store writes the bytes of its value whatever the type, so it needs no bitcast
	void SroaPass::uncastStoredValues() {
		for(const Slot& candidate : slots) {
			if(candidate.rejected) continue;
			for(Node* bitcast : candidate.bitcasts) {
				Node* value = bitcast;
				while(value->getOpcode() == Opcode::Bitcast) value = value->getInput(0);
				for(StoreNode* store : usersOfType<StoreNode>(bitcast))
					if(store->getValue() == bitcast) store->setInput(3, value);
			}
		}
	}

	// a load read only through bitcasts to one type loads that type, the bytes are the same
	void SroaPass::retypeLoads(Function& fn) {
		for(const Slot& candidate : slots) {
			if(candidate.rejected) continue;
			for(Node* bitcast : candidate.bitcasts) {
				if(!bitcast->hasUsers()) continue;
				LoadNode* load = dyn_cast<LoadNode>(bitcast->getInput(0));
				if(!load || load->isVolatile() || !detail::onlyBitcastTo(load, bitcast->getType()))
					continue;
				Node* ctrl = load->getControl();
				Node* mem = load->getMemory();
				Node* typed = fn.make(Opcode::Load, bitcast->getType(), {ctrl, mem, load->getPointer()});
				typed->setLoc(load->getLoc());
				List<Node*> loadCasts(load->getUsers().begin(), load->getUsers().end());
				for(Node* cast : loadCasts) cast->replaceAllUsesWith(typed);
			}
		}
	}

	// a promoted slot has no frame location left, a var that is the whole slot gets bindings instead
	void SroaPass::rebindDebugVars(Function& fn) {
		DebugBody* dbg = fn.getDebug();
		if(!dbg) return;
		for(U32 inst = 0; inst < dbg->vars.size(); ++inst) {
			DebugVarInst& var = dbg->vars[inst];
			U32 slot = var.slot ? accessOf[var.slot->getId()].slot : ~0u;
			if(slot == ~0u || slots[slot].rejected) continue;
			var.slot = nullptr;
			if(var.indirect) continue;
			if(Type* type = wholeSlotType(slot, var.var->type)) bindPromoted(*dbg, slot, inst, type);
		}
	}

	// the scalar type that is all of the slot and the var, in the same register file, else null
	Type* SroaPass::wholeSlotType(U32 slot, const DebugType* varType) const {
		const DebugType* var = detail::scalarOf(varType);
		const Slot& candidate = slots[slot];
		U32 sliceCount = candidate.sliceEnd - candidate.sliceBegin;
		Type* type = nullptr;
		if(sliceCount == 1 && slices[candidate.sliceBegin].offset == 0)
			type = slices[candidate.sliceBegin].type;
		else if(sliceCount == 0 && !candidate.stores.empty())
			type = candidate.stores[0]->getValue()->getType();
		if(!var || !type || type->isVec()) return nullptr;
		U32 size = type->byteSize(ptrBytes);
		B32 sameFile = (var->kind == DebugType::Kind::Float) == type->isFloat();
		U32 slotSize = candidate.alloc->getAllocType()->byteSize(ptrBytes);
		if(size != slotSize || size != var->size || !sameFile) return nullptr;
		return type;
	}

	// phi and merged values bind at their block start, stored values past their store
	void SroaPass::bindPromoted(DebugBody& dbg, U32 slot, U32 inst, Type* type) {
		const Slot& candidate = slots[slot];
		List<Pair<U32, U32>> order; // depth on the memory chain, store
		for(U32 i = 0; i < candidate.stores.size(); ++i) {
			U32 depth = storeDepth(slot, candidate.stores[i]);
			if(depth == ~0u) return;
			order.push_back({depth, i});
		}
		std::sort(order.begin(), order.end()); // a later store in a block binds later
		for(PhiNode* phi : candidate.phis) dbg.bind(inst, phi, phi->getRegion(), nullptr);
		for(auto [memPhi, value] : candidate.merges) {
			Node* bound = value->getType() == type ? value : nullptr;
			dbg.bind(inst, bound, memPhi->getRegion(), nullptr);
		}
		for(auto [depth, i] : order) {
			StoreNode* store = candidate.stores[i];
			Node* value = store->getValue()->getType() == type ? store->getValue() : nullptr;
			dbg.bind(inst, value, store->getControl(), detail::effectBefore(store->getMemory()));
		}
	}

	// the stores of the slot before store on its memory chain up to a merge, ~0u past kMaxWalk
	U32 SroaPass::storeDepth(U32 slot, StoreNode* store) const {
		U32 depth = 0;
		Node* mem = store->getMemory();
		for(U32 hops = 0; hops < kMaxWalk; ++hops) {
			if(StoreNode* before = dyn_cast<StoreNode>(mem))
				depth += accessOf[before->getId()].slot == slot;
			mem = memoryInput(detail::effectOf(mem));
			if(!mem) return depth;
		}
		return ~0u;
	}

	U32 SroaPass::commit(Function& fn) {
		rebindDebugVars(fn); // before the stores go
		U32 changed = 0;
		for(const Slot& candidate : slots) {
			if(candidate.rejected) continue;
			for(LoadNode* load : candidate.loads) load->replaceAllUsesWith(finalValue(load));
			for(StoreNode* store : candidate.stores) removeStore(fn, store);
			changed += (U32)(candidate.loads.size() + candidate.stores.size());
		}
		removeTrivialPhis();
		uncastStoredValues();
		retypeLoads(fn);
		return changed;
	}

	U32 SroaPass::runOnFunction(Function& fn, const TargetInfo& target) {
		if(fn.getAttrs().callsSetjmp) return 0; // longjmp brings back memory, not a redefined value
		ptrBytes = target.getPointerSizeInBytes();
		fn.eliminateDeadNodes();
		collectSlots(fn);
		if(slots.empty()) return 0;
		for(U32 slot = 0; slot < slots.size(); ++slot)
			if(!slots[slot].rejected) resolve(fn, slot);
		U32 changed = commit(fn);
		fn.eliminateDeadNodes();
		return changed;
	}
} // namespace rat
