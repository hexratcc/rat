#include "codegen/schedule.h"

#include "analysis/alias_analysis.h"
#include "ir/function.h"
#include "ir/module.h"
#include "ir/node.h"

namespace rat {
	Schedule::Schedule(const Function& fn, B32 placeNodes)
	: fn(fn) {
		buildBlocks();
		if(!placeNodes) return;
		List<I32> early(fn.idBound(), -1);
		guarded.assign(fn.idBound(), 0);
		scheduleEarly(floating, early);
		scheduleLate(floating, early);
		buildBlockLists();
	}

	void Schedule::buildBlocks() {
		U32 count = fn.idBound();
		headIndex.assign(count, -1);
		nodeBlock.assign(count, -1);
		scanNodes();
		buildCFG();
		computeRpo();
		computeDominators();
		computeLoops();
		computeHoistBounds();
	}

	Node* Schedule::requireProj(Node* n, U32 index) {
		Node* p = n->projection(index);
		assert(p && "expected projection is missing");
		return p;
	}

	B32 Schedule::isHeadNode(const Node* n) {
		if(isa<RegionNode>(n)) return true;
		if(const ProjNode* p = dyn_cast<ProjNode>(n)) {
			Node* prod = p->getProducer();
			if(isa<IfNode>(prod) || isa<SwitchNode>(prod)) return true;
			if(isa<StartNode>(prod) && p->getIndex() == 0) return true;
		}
		return false;
	}

	void Schedule::scanNodes() {
		for(Node* n : fn) {
			if(isFloating(n)) {
				floating.push_back(n);
			} else if(PhiNode* phi = dyn_cast<PhiNode>(n)) {
				if(phi->getType()->isData()) dataPhis.push_back(n);
			} else if(isa<AllocNode>(n)) {
				allocs.push_back(n);
			} else if(isHeadNode(n)) {
				I32 b = (I32)blocks.size();
				headIndex[n->getId()] = b;
				blocks.emplace_back();
				blocks.back().head = n;
				if(ProjNode* p = dyn_cast<ProjNode>(n))
					if(isa<StartNode>(p->getProducer())) entryBlock = b;
			}
		}
		assert(entryBlock >= 0 && "no entry block found");
	}

	I32 Schedule::headBlock(const Node* head) const {
		I32 b = blockOfHead(head);
		assert(b >= 0 && "control node has no block");
		return b;
	}

	I32 Schedule::ctrlBlock(Node* ctrl) const {
		Node* c = ctrl;
		while(headIndex[c->getId()] < 0) c = cast<ProjNode>(c)->getProducer()->getControlInput();
		I32 b = headIndex[c->getId()];
		for(Node* p = ctrl; p != c; p = cast<ProjNode>(p)->getProducer()->getControlInput())
			headIndex[p->getId()] = b;
		return b;
	}

	void Schedule::buildCFG() {
		List<Pair<U32, U32>> edges; // (succ, pred)
		for(I32 b = 0; b < (I32)blocks.size(); ++b) {
			setTerminator(b, walkBlock(b));
			for(I32 s : blocks[b].succs) edges.emplace_back(s, b);
		}
		detail::groupBy(edges, (U32)blocks.size(), predStart, predFlat);
	}

	void Schedule::pin(Node* n, I32 b) {
		nodeBlock[n->getId()] = b;
		pinned.push_back(n);
	}

	Schedule::BlockEnd Schedule::walkBlock(I32 b) {
		Node* cur = blocks[b].head;
		while(true) {
			BlockEnd end;
			Node* nextCall = nullptr;
			for(Node* u : cur->getUsers()) {
				if(isa<RegionNode>(u)) {
					for(U32 k = 0, e = u->getInputCount(); k < e; ++k)
						if(u->getInput(k) == cur) {
							end.gotoRegion = u;
							end.gotoIdx = (I32)k;
						}
					continue;
				}
				if(u->getControlInput() != cur) continue;
				if(isa<IfNode>(u) || isa<SwitchNode>(u))
					end.ifTerm = u;
				else if(isa<ReturnNode>(u))
					end.retTerm = u;
				else if(isMemWriter(u) || isStackOpcode(u->getOpcode()))
					pin(u, b);
				if(isa<CallNode>(u) || isa<AsmNode>(u)) nextCall = u;
			}
			if(!nextCall) return end;
			blocks[b].mayExit |= mayNotReturn(nextCall);
			cur = requireProj(nextCall, CallNode::controlProjIndex());
		}
	}

	void Schedule::setTerminator(I32 b, const BlockEnd& end) {
		Block& t = blocks[b];
		if(SwitchNode* sw = dyn_cast<SwitchNode>(end.ifTerm)) {
			t.term = TermKind::Switch;
			t.termNode = sw;
			for(U32 k = 0, e = sw->getSlotCount(); k < e; ++k)
				t.succs.push_back(headBlock(requireProj(sw, k)));
		} else if(end.ifTerm) {
			t.term = TermKind::Branch;
			t.termNode = end.ifTerm;
			t.succs.push_back(headBlock(requireProj(end.ifTerm, IfNode::thenProjIndex())));
			t.succs.push_back(headBlock(requireProj(end.ifTerm, IfNode::elseProjIndex())));
		} else if(end.retTerm) {
			t.term = TermKind::Return;
			t.termNode = end.retTerm;
		} else {
			assert(end.gotoRegion && "block has no terminator");
			t.term = TermKind::Goto;
			t.succs.push_back(headBlock(end.gotoRegion));
			t.gotoPredIdx = end.gotoIdx;
		}
	}

	void Schedule::computeRpo() {
		I32 count = (I32)blocks.size();
		post.assign(count, -1);
		List<I32> order;
		List<C8> visited(count, 0);

		struct Frame {
			I32 block;
			U32 next = 0;
		};

		List<Frame> stack;
		stack.reserve(count);
		visited[entryBlock] = 1;
		stack.push_back({entryBlock, 0});
		while(!stack.empty()) {
			Frame& f = stack.back();
			if(f.next < blocks[f.block].succs.size()) {
				I32 s = blocks[f.block].succs[f.next++];
				if(!visited[s]) {
					visited[s] = 1;
					stack.push_back({s, 0});
				}
			} else {
				post[f.block] = (I32)order.size();
				order.push_back(f.block);
				stack.pop_back();
			}
		}
		rpoOrder.assign(order.rbegin(), order.rend());
	}

	void Schedule::computeDominators() {
		blocks[entryBlock].idom = entryBlock;
		B32 changed = true;
		while(changed) {
			changed = false;
			for(I32 b : rpoOrder) {
				if(b == entryBlock) continue;
				I32 newIdom = -1;
				for(U32 k = predStart[b]; k < predStart[b + 1]; ++k) {
					I32 p = predFlat[k];
					if(blocks[p].idom == -1) continue;
					newIdom = (newIdom == -1) ? p : intersect(p, newIdom);
				}
				if(newIdom != -1 && blocks[b].idom != newIdom) {
					blocks[b].idom = newIdom;
					changed = true;
				}
			}
		}
		for(I32 b : rpoOrder)
			blocks[b].domDepth = (b == entryBlock) ? 0 : blocks[blocks[b].idom].domDepth + 1;
	}

	I32 Schedule::intersect(I32 a, I32 b) const {
		while(a != b) {
			while(post[a] < post[b]) a = blocks[a].idom;
			while(post[b] < post[a]) b = blocks[b].idom;
		}
		return a;
	}

	B32 Schedule::dominates(I32 a, I32 b) const {
		while(blocks[b].domDepth > blocks[a].domDepth) b = blocks[b].idom;
		return a == b;
	}

	I32 Schedule::lca(I32 a, I32 b) const {
		if(a < 0) return b;
		if(b < 0) return a;
		while(blocks[a].domDepth > blocks[b].domDepth) a = blocks[a].idom;
		while(blocks[b].domDepth > blocks[a].domDepth) b = blocks[b].idom;
		while(a != b) {
			a = blocks[a].idom;
			b = blocks[b].idom;
		}
		return a;
	}

	void Schedule::computeLoops() {
		I32 count = (I32)blocks.size();
		List<I32> backHead(count, -1); // header -> first back-edge
		List<I32> backNext;						 // back-edge -> next edge of the same header
		List<I32> backFrom;						 // back-edge -> tail block
		for(I32 b = 0; b < count; ++b)
			for(I32 s : blocks[b].succs) {
				if(!dominates(s, b)) // b -> s is a back-edge, s is a loop header
					continue;
				backFrom.push_back(b);
				backNext.push_back(backHead[s]);
				backHead[s] = (I32)backFrom.size() - 1;
			}

		List<U32> stamp(count, 0);
		U32 gen = 0;
		List<I32> stack;
		for(I32 h = 0; h < count; ++h) {
			if(backHead[h] < 0) continue;
			U32 g = ++gen;
			stamp[h] = g; // header bounds the backward walk
			++blocks[h].loopDepth;
			for(I32 e = backHead[h]; e >= 0; e = backNext[e]) {
				I32 b = backFrom[e];
				if(stamp[b] != g) {
					stamp[b] = g;
					++blocks[b].loopDepth;
					stack.push_back(b);
				}
				while(!stack.empty()) {
					I32 x = stack.back();
					stack.pop_back();
					for(U32 k = predStart[x]; k < predStart[x + 1]; ++k)
						if(I32 p = predFlat[k]; stamp[p] != g) { // stops at the header
							stamp[p] = g;
							++blocks[p].loopDepth;
							stack.push_back(p);
						}
				}
			}
		}
	}

	// a hoist only ever moves a node to a shallower loop, so record how shallow the
	// idom path gets: straight-line code then never has to walk it
	void Schedule::computeHoistBounds() {
		for(I32 b : rpoOrder) {
			Block& bl = blocks[b];
			bl.minDepthAbove = bl.loopDepth;
			if(b != entryBlock) bl.minDepthAbove = std::min(bl.loopDepth, blocks[bl.idom].minDepthAbove);
		}
	}

	B32 Schedule::isFloating(const Node* n) {
		Opcode op = n->getOpcode();
		if(op == Opcode::Alloc) return false;
		if(op == Opcode::Global) return true;
		if(op == Opcode::Constant)
			return n->getType()->isFloat() && n->getType()->getFloatWidth() != 128;
		if(op == Opcode::Load || op == Opcode::Select) return true;
		return isArithmeticOpcode(op) || isVectorUtilOpcode(op);
	}

	B32 Schedule::mayTrap(const Node* n) {
		Opcode op = n->getOpcode();
		if(op == Opcode::Load) return true;
		if(op != Opcode::SDiv && op != Opcode::UDiv && op != Opcode::SRem && op != Opcode::URem)
			return false;
		const ConstantNode* c = dyn_cast<ConstantNode>(cast<BinaryNode>(n)->getRHS());
		if(!c) return true;
		I64 d = signExtend(c->getValue(), n->getType()->getIntWidth());
		B32 isSigned = op == Opcode::SDiv || op == Opcode::SRem;
		return d == 0 || (isSigned && d == -1); // INT_MIN / -1 traps
	}

	// a load inside a global this module defines cannot fault, so it may run before a branch
	B32 Schedule::loadsGlobal(const Node* n) const {
		const LoadNode* l = dyn_cast<LoadNode>(n);
		if(!l) return false;
		const GlobalNode* g = dyn_cast<GlobalNode>(l->getPointer());
		if(!g) return false;
		const Global* obj = fn.getModule().getGlobal(g->getSymbol());
		return obj && !obj->isAlias() && obj->getType()->byteSize(8) >= l->getType()->byteSize(8);
	}

	B32 Schedule::isGuarded(const Node* n) const {
		if(isa<LoadNode>(n)) return false;
		if(mayTrap(n)) return true;
		for(U32 i = 0, e = n->getInputCount(); i < e; ++i)
			if(const Node* in = n->getInput(i); in && guarded[in->getId()]) return true;
		return false;
	}

	I32 Schedule::hoistTarget(const Node* n, I32 late, I32 early) const {
		if(const LoadNode* l = dyn_cast<LoadNode>(n); l && l->isVolatile())
			return late; // runs exactly where the program reads it
		if(blocks[late].minDepthAbove >= blocks[late].loopDepth)
			return late; // nothing above is shallower, so the walk cannot move it
		Opcode op = n->getOpcode();
		B32 remat = op == Opcode::Constant || op == Opcode::Global;
		B32 trapping = (mayTrap(n) && !loadsGlobal(n)) || guarded[n->getId()];
		I32 cur = late, pick = late;
		while(true) {
			if(blocks[cur].loopDepth < blocks[pick].loopDepth) {
				pick = cur;
				if(remat) break; // first depth drop only
			}
			if(cur == early || cur == entryBlock) break;
			I32 next = blocks[cur].idom;
			if(next == cur) break;
			if(trapping && blocks[next].succs.size() != 1) break;
			if(guarded[n->getId()] && blocks[cur].mayExit) break;
			cur = next;
		}
		return pick;
	}

	// pinned nodes and the call or asm a projection reads are placed already, -1 is no constraint
	I32 Schedule::fixedDataBlock(Node* n, const List<I32>& early) const {
		if(isFloating(n)) return early[n->getId()];
		if(PhiNode* phi = dyn_cast<PhiNode>(n)) return blockOfHead(phi->getRegion());
		if(ProjNode* p = dyn_cast<ProjNode>(n)) return blockOf(p->getProducer());
		return blockOf(n);
	}

	// depth-first, inputs before users, so each node is visited once with its inputs final
	void Schedule::scheduleEarly(const List<Node*>& work, List<I32>& early) {
		List<Pair<Node*, U32>> stack; // node, next input
		for(Node* root : work) {
			if(early[root->getId()] >= 0) continue;
			stack.push_back({root, 0});
			while(!stack.empty()) {
				Node* n = stack.back().first;
				if(Node* in = pendingInput(n, stack.back().second, early)) {
					stack.push_back({in, 0});
					continue;
				}
				stack.pop_back();
				I32 e = deepestInput(n, early);
				// a load's placement follows from its home block alone
				if(isa<LoadNode>(n)) e = hoistTarget(n, homeBlock(n), e);
				early[n->getId()] = e;
				guarded[n->getId()] = isGuarded(n);
			}
		}
	}

	// the next floating input without an early block
	Node* Schedule::pendingInput(const Node* n, U32& next, const List<I32>& early) {
		for(U32 e = n->getInputCount(); next < e; ++next) {
			Node* in = n->getInput(next);
			if(in && early[in->getId()] < 0 && isFloating(in)) return in;
		}
		return nullptr;
	}

	I32 Schedule::deepestInput(const Node* n, const List<I32>& early) const {
		I32 e = entryBlock;
		U32 first = isa<LoadNode>(n) ? 1 : 0;
		for(U32 i = first, ie = n->getInputCount(); i < ie; ++i) {
			Node* in = n->getInput(i);
			if(!in) continue;
			I32 b = fixedDataBlock(in, early);
			if(b >= 0 && blocks[b].domDepth > blocks[e].domDepth) e = b;
		}
		return e;
	}

	I32 Schedule::useBlock(Node* u, Node* n) const {
		if(PhiNode* phi = dyn_cast<PhiNode>(u)) {
			I32 rb = headBlock(phi->getRegion());
			I32 acc = -1;
			for(U32 i = 0, e = phi->getValueCount(); i < e; ++i)
				if(phi->getValue(i) == n) acc = lca(acc, ctrlBlock(blocks[rb].head->getInput(i)));
			return acc < 0 ? rb : acc;
		}
		I32 b = nodeBlock[u->getId()];
		if(b >= 0) return b;
		if(isa<ReturnNode>(u) || isa<IfNode>(u)) return homeBlock(u);
		return -1;
	}

	void Schedule::place(Node* n, I32 late, const List<I32>& early) {
		nodeBlock[n->getId()] = hoistTarget(n, late, early[n->getId()]);
	}

	void Schedule::scheduleLate(const List<Node*>& work, const List<I32>& early) {
		List<U8> done(fn.idBound(), 0);
		List<Pair<Node*, U32>> stack; // node, next user
		for(U32 wi = (U32)work.size(); wi-- > 0;) {
			if(done[work[wi]->getId()]) continue;
			stack.push_back({work[wi], 0});
			while(!stack.empty()) {
				Node* n = stack.back().first;
				if(Node* u = pendingUser(n, stack.back().second, done)) {
					stack.push_back({u, 0});
					continue;
				}
				stack.pop_back();
				done[n->getId()] = 1;
				I32 late = lateBlock(n);
				if(late >= 0) place(n, late, early);
			}
		}
	}

	Node* Schedule::pendingUser(const Node* n, U32& next, const List<U8>& done) {
		if(isa<LoadNode>(n)) return nullptr;
		NodeSpan users = n->getUsers();
		for(; next < users.size(); ++next)
			if(!done[users[next]->getId()] && isFloating(users[next])) return users[next];
		return nullptr;
	}

	I32 Schedule::lateBlock(Node* n) const {
		// floating loads move up from where they were built but never
		// below it, so the home block is a sound late bound
		if(isa<LoadNode>(n)) return homeBlock(n);
		I32 late = -1;
		for(Node* u : n->getUsers()) late = lca(late, useBlock(u, n));
		return late; // -1 when no use is placed
	}

	// a head starts its block, a call or asm control proj follows its producer
	I32 Schedule::anchorBlock(const Node* ctrl) const {
		if(I32 b = blockOfHead(ctrl); b >= 0) return b;
		const ProjNode* p = dyn_cast<ProjNode>(ctrl);
		return p ? blockOf(p->getProducer()) : -1;
	}

	NodeSpan Schedule::phis(I32 b) const {
		return NodeSpan{phiFlat.data() + phiStart[b], (U32)(phiStart[b + 1] - phiStart[b])};
	}

	NodeSpan Schedule::nodes(I32 b) const {
		return NodeSpan{nodeFlat.data() + nodeStart[b], (U32)(nodeStart[b + 1] - nodeStart[b])};
	}

	B32 Schedule::emitsEarly(const Node* n) {
		NodeSpan users = n->getUsers();
		if(users.empty() || isa<LoadNode>(n) || !isFloating(n)) return true;
		for(Node* u : users)
			if(!isa<PhiNode>(u)) return true;
		B32 readsUser = false;
		for(U32 i = 0, e = n->getInputCount(); i < e; ++i) {
			Node* in = n->getInput(i);
			B32 user = std::find(users.begin(), users.end(), in) != users.end();
			if(!user && !isa<ConstantNode>(in)) return true;
			readsUser |= user;
		}
		return !readsUser;
	}

	void Schedule::buildBlockLists() {
		U32 nb = (U32)blocks.size();
		List<Pair<U32, Node*>> keyed; // (block, node)
		for(Node* phi : dataPhis) keyed.emplace_back(headBlock(cast<PhiNode>(phi)->getRegion()), phi);
		detail::groupBy(keyed, nb, phiStart, phiFlat);

		// placed nodes in function (id) order, induction steps last
		List<Node*> listed;
		for(Node* n : floating)
			if(nodeBlock[n->getId()] >= 0) listed.push_back(n);
		auto mid = listed.insert(listed.end(), pinned.begin(), pinned.end());
		std::sort(mid, listed.end(), detail::earlierId);
		std::inplace_merge(listed.begin(), mid, listed.end(), detail::earlierId);
		std::stable_partition(listed.begin(), listed.end(), emitsEarly);
		keyed.clear();
		for(Node* n : listed) keyed.emplace_back(nodeBlock[n->getId()], n);
		detail::groupBy(keyed, nb, nodeStart, nodeFlat);

		TopoScratch scratch;
		scratch.localOf.assign(fn.idBound(), -1);
		scratch.stHead.assign(fn.idBound(), -1);
		scratch.stackTail.assign(fn.idBound(), -1);
		AliasAnalysis aa(8, AliasAnalysis::restrictFacts(fn), fn.idBound());
		for(U32 b = 0; b < nb; ++b) {
			Node** blockNodes = nodeFlat.data() + nodeStart[b];
			U32 nodeCount = (U32)(nodeStart[b + 1] - nodeStart[b]);
			topoOrder(blockNodes, nodeCount, aa, scratch);
		}
	}

	B32 Schedule::isMemWriter(const Node* n) {
		return isa<StoreNode>(n) || isa<CallNode>(n) || isa<AsmNode>(n) || isa<StackRestoreNode>(n);
	}

	namespace detail {
		B32 storeMayAliasLoad(const AliasAnalysis& aa, const StoreNode* st, const LoadNode* ld) {
			U32 stSize = aa.getAccessSize(st);
			U32 ldSize = aa.getAccessSize(ld);
			return aa.alias(st->getPointer(), stSize, ld->getPointer(), ldSize) != AliasResult::NoAlias;
		}

		B32 earlierId(const Node* a, const Node* b) { return a->getId() < b->getId(); }
	} // namespace detail

	B32 Schedule::TopoScratch::writtenHere(const Node* m) const {
		if(const ProjNode* p = dyn_cast<ProjNode>(m)) m = p->getProducer();
		return isMemWriter(m) && local(m) >= 0;
	}

	// extra ordering edges
	void Schedule::TopoScratch::addEdge(Node* before, Node* after) {
		if(before == after) return;
		I32 bi = local(before), ai = local(after);
		if(bi < 0 || ai < 0) return;
		backward |= bi > ai;
		waitFor.push_back(bi);
		waitNext.push_back(waitHead[ai]);
		waitHead[ai] = (I32)waitFor.size() - 1;
	}

	void Schedule::TopoScratch::pushUnlisted(I32 i) {
		if(i < 0 || visits[i] == Visit::Listed) return;
		assert(visits[i] == Visit::None && "cycle in intra-block schedule");
		pending.push_back(i);
	}

	// all that nodes[i] waits for, the last one pushed is listed first
	void Schedule::TopoScratch::pushWaits(NodeSpan nodes, I32 i) {
		for(U32 j = nodes[i]->getInputCount(); j-- > 0;) pushUnlisted(local(nodes[i]->getInput(j)));
		for(I32 e = waitHead[i]; e >= 0; e = waitNext[e]) pushUnlisted(waitFor[e]);
	}

	void Schedule::listInOrder(NodeSpan nodes, TopoScratch& s) {
		s.out.clear();
		s.visits.assign(nodes.size(), Visit::None);
		for(U32 root = 0; root < nodes.size(); ++root) {
			s.pushUnlisted((I32)root);
			while(!s.pending.empty()) {
				I32 i = s.pending.back();
				if(s.visits[i] == Visit::None) {
					s.visits[i] = Visit::Entered;
					s.pushWaits(nodes, i);
					continue;
				}
				s.pending.pop_back();
				if(s.visits[i] == Visit::Listed) continue;
				s.visits[i] = Visit::Listed;
				s.out.push_back(nodes[i]);
			}
		}
	}

	// reorders nodes[0, k) in place
	void Schedule::topoOrder(Node** nodes, U32 k, const AliasAnalysis& aa, TopoScratch& s) const {
		if(k < 2) return;
		for(U32 i = 0; i < k; ++i) s.localOf[nodes[i]->getId()] = (I32)i;
		s.waitHead.assign(k, -1);
		s.waitNext.clear();
		s.waitFor.clear();
		s.entry = -1;
		s.backward = false;
		addOrderEdges(NodeSpan{nodes, k}, s);
		addStackEdges(NodeSpan{nodes, k}, s);
		addAntiDeps(NodeSpan{nodes, k}, aa, s);
		addTrapEdges(NodeSpan{nodes, k}, s);

		if(s.backward) listInOrder(NodeSpan{nodes, k}, s);

		for(U32 i = 0; i < k; ++i) s.localOf[nodes[i]->getId()] = -1;
		for(I32 sid : s.touchedSt) s.stHead[sid] = s.stackTail[sid] = -1;
		s.touchedSt.clear();

		if(s.backward) std::copy(s.out.begin(), s.out.end(), nodes);
	}

	// a load runs before the first writer on its state's chain that may clobber it
	void Schedule::addAntiDeps(NodeSpan nodes, const AliasAnalysis& aa, TopoScratch& s) {
		s.chain.clear();
		s.farLoads.clear();
		for(U32 i = 0; i < nodes.size(); ++i) {
			LoadNode* ld = dyn_cast<LoadNode>(nodes[i]);
			if(!ld || !ld->getMemory()) continue;
			I32 start = s.stHead[ld->getMemory()->getId()];
			if(start < 0 && !s.writtenHere(ld->getMemory())) start = s.entry;
			if(start < 0) continue;
			StoreNode* st = dyn_cast<StoreNode>(nodes[start]);
			if(!st || detail::storeMayAliasLoad(aa, st, ld))
				s.addEdge(ld, nodes[start]);
			else
				s.farLoads.push_back({start, (I32)i});
		}
		if(!s.farLoads.empty()) addFarAntiDeps(nodes, aa, s);
	}

	B32 Schedule::mayNotReturn(const Node* n) {
		if(const AsmNode* a = dyn_cast<AsmNode>(n)) return !a->getText().empty();
		return isa<CallNode>(n);
	}

	void Schedule::addTrapEdges(NodeSpan nodes, TopoScratch& s) {
		s.calls.clear();
		for(U32 i = 0; i < nodes.size(); ++i) {
			if(isa<LoadNode>(nodes[i]) || !mayTrap(nodes[i])) continue;
			if(s.calls.empty() && !numberCalls(nodes, s)) return;
			if(I32 c = needOf(nodes, i, s); c > 0) s.addEdge(nodes[s.calls[c - 1]], nodes[i]);
		}
	}

	B32 Schedule::numberCalls(NodeSpan nodes, TopoScratch& s) {
		s.callPos.assign(nodes.size(), -1);
		s.need.assign(nodes.size(), -1);
		for(I32 w = s.entry; w >= 0;) {
			Node* out = nodes[w];
			s.callPos[w] = (I32)s.calls.size();
			if(mayNotReturn(out)) s.calls.push_back(w);
			if(isa<CallNode>(out) || isa<AsmNode>(out))
				out = out->projection(CallNode::memoryProjIndex());
			w = -1;
			if(out) w = s.stHead[out->getId()];
		}
		return !s.calls.empty();
	}

	I32 Schedule::callsBefore(const Node* n, const TopoScratch& s) {
		Node* w = memoryInput(n);
		if(!w) return 0;
		if(ProjNode* p = dyn_cast<ProjNode>(w)) w = p->getProducer();
		I32 wi = s.local(w);
		if(wi < 0 || s.callPos[wi] < 0) return 0;
		return s.callPos[wi] + mayNotReturn(w);
	}

	I32 Schedule::needOf(NodeSpan nodes, U32 i, TopoScratch& s) {
		s.needStack.clear();
		s.needStack.push_back({(I32)i, 0});
		while(!s.needStack.empty()) {
			auto [j, next] = s.needStack.back();
			NodeSpan users = nodes[j]->getUsers();
			if(next < users.size()) {
				++s.needStack.back().second;
				I32 ui = s.local(users[next]);
				if(ui >= 0 && isFloating(users[next]) && !isa<LoadNode>(users[next]) && s.need[ui] < 0)
					s.needStack.push_back({ui, 0});
				continue;
			}
			I32 need = (I32)s.calls.size();
			for(Node* u : users) {
				I32 ui = s.local(u);
				if(ui >= 0 && isFloating(u) && !isa<LoadNode>(u))
					need = std::min(need, s.need[ui]);
				else if(ui >= 0)
					need = std::min(need, callsBefore(u, s));
			}
			s.need[j] = need;
			s.needStack.pop_back();
		}
		return s.need[i];
	}

	void Schedule::rankWriters(NodeSpan nodes, TopoScratch& s) {
		U32 k = (U32)nodes.size();
		s.rank.assign(k, -1);
		for(U32 i = 0; i < k; ++i) {
			Node* mem = memoryInput(nodes[i]);
			if(!mem || !isMemWriter(nodes[i])) continue;
			if(isa<StoreNode>(mem) && s.local(mem) >= 0 && s.stHead[mem->getId()] == (I32)i)
				continue; // inside the chain of mem
			for(I32 w = (I32)i; w >= 0; w = s.stHead[nodes[w]->getId()]) {
				s.rank[w] = (I32)s.chain.size();
				s.chain.push_back(w);
				if(!isa<StoreNode>(nodes[w])) break;
			}
			s.chain.push_back(-1);
		}
	}

	void Schedule::LaterStores::add(U32 store, const Addr& addr, U32 size) {
		all.add(store, addr.group);
		if(!addr.object || !addr.param) unrestricted.add(store, addr.group);
		if(addr.object)
			objects[addr.object].add(store, addr.group);
		else
			firstWild = store;
		I64 end = addr.offset + size;
		for(I64 from = addr.offset; from < end; from = LoadCanonPass::blockEnd(from, end)) {
			std::array<U32, LoadCanonPass::kVecBytes>& writers = blocks[{addr.group, from >> 4}];
			std::fill_n(&writers[from & 15], LoadCanonPass::blockEnd(from, end) - from, store);
		}
	}

	U32 Schedule::LaterStores::firstClobber(const Addr& addr, U32 size) const {
		U32 first = 0;
		if(!addr.object)
			first = (addr.param ? unrestricted : all).outside(addr.group);
		else if(auto it = objects.find(addr.object); it != objects.end())
			first = std::max(firstWild, it->second.outside(addr.group));
		else
			first = firstWild;
		I64 end = addr.offset + size;
		for(I64 from = addr.offset; from < end; from = LoadCanonPass::blockEnd(from, end)) {
			auto it = blocks.find({addr.group, from >> 4});
			if(it == blocks.end()) continue;
			for(I64 byte = from; byte < LoadCanonPass::blockEnd(from, end); ++byte)
				first = std::max(first, it->second[byte & 15]);
		}
		return first;
	}

	void Schedule::addFarAntiDeps(NodeSpan nodes, const AliasAnalysis& aa, TopoScratch& s) {
		rankWriters(nodes, s);
		for(auto& [writer, load] : s.farLoads) writer = s.rank[writer];
		std::sort(s.farLoads.begin(), s.farLoads.end());
		assert(s.farLoads[0].first >= 0 && "writer outside every chain");
		LaterStores later;
		U32 count = (U32)s.chain.size();
		U32 chainEnd = 0; // the next writer that is no store, or the end of the chain
		for(U32 number = 1; !s.farLoads.empty(); ++number) {
			I32 position = (I32)(count - number);
			I32 w = s.chain[position];
			if(StoreNode* st = w < 0 ? nullptr : dyn_cast<StoreNode>(nodes[w]))
				later.add(number, aa.addr(st->getPointer()), aa.getAccessSize(st));
			else
				chainEnd = number;
			for(; !s.farLoads.empty() && s.farLoads.back().first == position; s.farLoads.pop_back()) {
				LoadNode* ld = cast<LoadNode>(nodes[s.farLoads.back().second]);
				U32 first = later.firstClobber(aa.addr(ld->getPointer()), aa.getAccessSize(ld));
				I32 clobber = s.chain[count - std::max(first, chainEnd)];
				if(clobber >= 0) s.addEdge(ld, nodes[clobber]);
			}
		}
	}

	void Schedule::addOrderEdges(NodeSpan nodes, TopoScratch& s) {
		for(U32 i = 0; i < nodes.size(); ++i) {
			Node* n = nodes[i];
			Node* mem = memoryInput(n);
			Node* prod = mem;
			if(ProjNode* p = dyn_cast<ProjNode>(prod)) prod = p->getProducer();
			if(prod && isMemWriter(prod)) s.addEdge(prod, n);
			if(mem && isMemWriter(n)) {
				if(s.stHead[mem->getId()] < 0) s.touchedSt.push_back((I32)mem->getId());
				s.stHead[mem->getId()] = (I32)i;
				if(s.entry < 0 && !s.writtenHere(mem)) s.entry = (I32)i;
			}
			for(U32 j = 0, e = n->getInputCount(); j < e; ++j) {
				Node* in = n->getInput(j);
				s.backward |= s.local(in) > (I32)i;
				if(ProjNode* p = dyn_cast<ProjNode>(in)) s.addEdge(p->getProducer(), n);
			}
		}
	}

	// a save or alloc reads its state like a load, ids order them within one state
	void Schedule::addStackEdges(NodeSpan nodes, TopoScratch& s) {
		for(U32 i = 0; i < nodes.size(); ++i) {
			Node* n = nodes[i];
			if(!isStackOpcode(n->getOpcode()) || isa<StackRestoreNode>(n))
				continue; // a restore is a plain writer
			U32 state = memoryInput(n)->getId();
			if(I32 prev = s.stackTail[state]; prev >= 0)
				s.addEdge(nodes[prev], n);
			else
				s.touchedSt.push_back((I32)state);
			s.stackTail[state] = (I32)i;
			// it runs before the writer that ends its state
			if(I32 w = s.stHead[state]; w >= 0) s.addEdge(n, nodes[w]);
		}
	}
} // namespace rat
