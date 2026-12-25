#include "ir/function.h"

#include "ir/module.h"

namespace rat {
	static_assert(AsmNode::controlProjIndex() == CallNode::controlProjIndex());
	static_assert(AsmNode::memoryProjIndex() == CallNode::memoryProjIndex());

	Module& Function::getModule() const { return *mod; }
	TypeContext& Function::types() const { return *mod; }

	Function::Function(Module& module, String name, const List<Type*>& params, Type* ret)
	: mod(&module),
		name(std::move(name)),
		paramTypes(params),
		retType(ret) {
		// build the start tuple
		List<Type*> startElems{ctrlTy(), memTy()};
		startElems.insert(startElems.end(), paramTypes.begin(), paramTypes.end());

		start = cast<StartNode>(make(Opcode::Start, mod->getTuple(startElems), {}));
		stop = cast<StopNode>(make(Opcode::Stop, ctrlTy(), {}));
		paramCache.resize(paramTypes.size());

		memVar = newVar("mem", memTy());

		cur = createBlock();
		cur->ctrl = proj(start, StartNode::controlProjIndex(), ctrlTy(), "ctrl");
		cur->sealed = true;
		set(memVar, proj(start, StartNode::memoryProjIndex(), memTy(), "mem"));
	}

	Node* Function::param(U32 index) {
		Node*& p = paramCache[index];
		if(!p) {
			String label = "arg" + std::to_string(index);
			p = proj(start, StartNode::paramProjIndex(index), paramTypes[index], label.c_str());
		}
		return p;
	}

	Node* Function::make(Opcode op, Type* type, NodeSpan inputs, I64 imm) {
		if(op == Opcode::Constant && type->isInt()) imm = normalizeConst(imm, type->getIntWidth());
		Node* node = arena.make<Node>(*this, op, type, inputs, imm);
		nodes.push_back(node);
		return node;
	}

	Node* Function::make(Opcode op, Type* type, std::initializer_list<Node*> inputs, I64 imm) {
		return make(op, type, NodeSpan(inputs.begin(), (U32)inputs.size()), imm);
	}

	Node* Function::constFloat(Type* type, F64 value) {
		if(type->getFloatWidth() == 32) {
			F32 f = (F32)value;
			U32 u;
			std::memcpy(&u, &f, sizeof(u));
			return constInt(type, (I64)(U64)u);
		}
		I64 bits;
		std::memcpy(&bits, &value, sizeof(bits));
		return constInt(type, bits);
	}

	Node* Function::load(Type* ty, Node* ptr, B32 isVolatile) {
		Node* l = make(Opcode::Load, ty, {control(), mem(), ptr});
		if(isVolatile) {
			l->setFlag(NodeFlag::Volatile, true);
			inlineAsm(String(), {l});
		}
		return l;
	}

	void Function::store(Node* pointer, Node* value, B32 isVolatile) {
		Node* s = make(Opcode::Store, memTy(), {control(), mem(), pointer, value});
		s->setFlag(NodeFlag::Volatile, isVolatile);
		set(memVar, s);
		lastEffect = s;
	}

	Node* Function::global(const String& name) {
		Node* g = make(Opcode::Global, ptrTy(), {});
		g->setText(name);
		return g;
	}

	Node* Function::alloc(Type* type, U32 align) {
		Node* a = make(Opcode::Alloc, ptrTy(), {}, align);
		a->setAllocType(type);
		return a;
	}

	Node* Function::stackAlloc(Node* byteCount) {
		return make(Opcode::StackAlloc, ptrTy(), {control(), mem(), byteCount});
	}

	Node* Function::stackRestore(Node* saved) {
		Node* restore = make(Opcode::StackRestore, memTy(), {control(), mem(), saved});
		set(memVar, restore);
		return restore;
	}

	void Function::bindEffects(Node* n) {
		lastEffect = n;
		Node* ctrlProj = proj(n, CallNode::controlProjIndex(), ctrlTy(), "ctrl");
		if(cur->ctrl) cur->ctrl = ctrlProj;
		set(memVar, proj(n, CallNode::memoryProjIndex(), memTy(), "mem"));
	}

	// inputs are control, memory, the target pointer of an indirect call, then the call arguments
	Node* Function::call(const String& callee,
											 Type* retType,
											 const Nodes& args,
											 B32 varArgs,
											 const CallAbi& abi,
											 Node* target) {
		List<Node*> ins{control(), mem()};
		if(target) ins.push_back(target);
		ins.insert(ins.end(), args.begin(), args.end());
		List<Type*> elems{ctrlTy(), memTy()};
		if(retType) elems.push_back(retType);
		CallNode* c = cast<CallNode>(make(Opcode::Call, mod->getTuple(elems), ins));
		c->setText(callee);
		c->setFlag(NodeFlag::Indirect, target != nullptr);
		c->setFlag(NodeFlag::FixedArgs, !varArgs);
		c->setAbi(abi);
		bindEffects(c);
		if(retType) return proj(c, CallNode::valueProjIndex(), retType, "ret");
		return nullptr;
	}

	void Function::inlineAsm(const String& text, const Nodes& args) {
		List<Node*> ins{control(), mem()};
		ins.insert(ins.end(), args.begin(), args.end());
		Node* a = make(Opcode::Asm, mod->getTuple({ctrlTy(), memTy()}), ins);
		a->setText(text);
		bindEffects(a);
	}

	ProjNode* Function::proj(Node* tuple, U32 index, Type* type, const C8* label) {
		ProjNode* p = cast<ProjNode>(make(Opcode::Proj, type, {tuple}, index));
		p->setLabel(label);
		return p;
	}
	PhiNode* Function::phi(Type* type, RegionNode* region, const Nodes& values) {
		List<Node*> ins{region};
		ins.insert(ins.end(), values.begin(), values.end());
		return cast<PhiNode>(make(Opcode::Phi, type, ins));
	}

	Function::Block* Function::createBlock(String) { return arena.make<Block>(); }

	Function::Block* Function::createLoopHeader(String) {
		Block* b = createBlock();
		b->region = cast<RegionNode>(make(Opcode::Region, ctrlTy(), {}));
		b->region->setFlag(NodeFlag::LoopHeader, true);
		b->ctrl = b->region;
		return b;
	}

	void Function::addEdge(Node* exit, Block* to) {
		to->preds.push_back(exit);
		to->predBlocks.push_back(cur);
		if(to->region) to->region->addInput(exit);
	}

	void Function::seal(Block* block) {
		if(!block->ctrl && block->preds.size() == 1) block->ctrl = block->preds[0];
		if(!block->ctrl && block->preds.size() >= 2) {
			block->region = cast<RegionNode>(make(Opcode::Region, ctrlTy(), block->preds));
			block->ctrl = block->region;
		}
		for(auto& [var, phi] : block->incompletePhis) addPhiOperands(var, phi, block);
		block->incompletePhis.clear();
		block->sealed = true;
	}

	void Function::enterBlock(Block* block) {
		seal(block);
		setInsertBlock(block);
	}

	void Function::jmp(Block* target) {
		if(cur->ctrl) addEdge(cur->ctrl, target);
		cur->finished = true;
	}

	// multi-way jump, slot i of the range-checked selector goes to targets[i]
	void Function::switchJump(Node* selector, const List<Block*>& targets) {
		if(cur->ctrl) {
			List<Type*> elems(targets.size(), ctrlTy());
			Node* sw = make(Opcode::Switch, mod->getTuple(elems), {control(), selector});
			for(U32 i = 0; i < (U32)targets.size(); ++i)
				addEdge(proj(sw, i, ctrlTy(), "case"), targets[i]);
		}
		cur->finished = true;
	}

	void Function::jumpif(Node* cond, Block* target) {
		Block* fall = createBlock("ft"); // the false path falls through into it
		if(cur->ctrl) {
			Node* branch = make(Opcode::If, mod->getTuple({ctrlTy(), ctrlTy()}), {control(), cond});
			addEdge(proj(branch, IfNode::thenProjIndex(), ctrlTy(), "then"), target);
			addEdge(proj(branch, IfNode::elseProjIndex(), ctrlTy(), "else"), fall);
		}
		cur->finished = true;
		enterBlock(fall);
	}

	Function::Var Function::newVar(String, Type* type) {
		varTypes.push_back(type);
		return (Var)(varTypes.size() - 1);
	}

	Function::Var Function::declareLocal(String name, Node* init) {
		Var v = newVar(std::move(name), init->getType());
		set(v, init);
		return v;
	}

	void Function::set(Var var, Node* value) {
		cacheDef(cur, var, value);
		noteBinding(var, value, cur->ctrl, lastEffect);
	}

	void Function::bindVar(Var var, U32 inst) {
		if(varInst.size() <= var) varInst.resize(var + 1, 0);
		varInst[var] = inst + 1;
	}

	void Function::bindDebug(U32 inst, Node* value) {
		if(cur->ctrl) debug->bind(inst, value, cur->ctrl, lastEffect);
	}

	// for a debug bound var, a phi binds after no effect as it holds from its block start
	void Function::noteBinding(Var var, Node* value, Node* anchor, Node* after) {
		if(var < varInst.size() && varInst[var] && anchor)
			debug->bind(varInst[var] - 1, value, anchor, after);
	}

	Node** Function::findDef(Block* block, Var var) {
		for(U32 i = (U32)block->defs.size(); i > 0; --i)
			if(block->defs[i - 1].first == var) return &block->defs[i - 1].second;
		return nullptr;
	}

	void Function::cacheDef(Block* block, Var var, Node* val) {
		if(Node** slot = findDef(block, var))
			*slot = val;
		else
			block->defs.push_back({var, val});
		if(PhiNode* p = dyn_cast<PhiNode>(val)) phiDefSites[p].push_back({block, var});
	}

	Node* Function::read(Var var, Block* block) {
		Node** slot = findDef(block, var);
		if(slot && *slot) return *slot;
		return readRecursive(var, block);
	}

	Node* Function::readRecursive(Var var, Block* block) {
		Node* val = nullptr;
		if(block->sealed && block->preds.size() == 1) {
			val = read(var, block->predBlocks[0]);
		} else if(block->preds.empty() && block->ctrl && !block->region) {
			// no def reached the entry, ie. a goto skipped it (only the entry has control but no region)
			val = constInt(varTypes[var], 0);
		} else {
			PhiNode* p = phi(varTypes[var], block->region, {});
			noteBinding(var, p, block->ctrl, nullptr);
			if(!block->sealed) {
				// an incomplete phi in an unsealed loop header, seal() completes it
				if(block->preds.empty()) block->entryless = true;
				block->incompletePhis.push_back({var, p});
				val = p;
			} else {
				cacheDef(block, var, p); // break cycles before reading predecessors
				val = addPhiOperands(var, p, block);
			}
		}
		cacheDef(block, var, val);
		return val;
	}

	Node* Function::addPhiOperands(Var var, PhiNode* phi, Block* block) {
		for(Block* p : block->predBlocks)
			phi->addInput(read(var, p)); // aligns with region inputs by order
		if(block->entryless) return phi;
		return tryRemoveTrivialPhi(phi);
	}

	void Function::replacePhiEverywhere(PhiNode* phi, Node* with) {
		phi->replaceAllUsesWith(with);
		auto it = phiDefSites.find(phi);
		if(it == phiDefSites.end()) return;
		List<Pair<Block*, Var>> sites = std::move(it->second);
		phiDefSites.erase(it);
		for(const auto& [block, var] : sites) {
			Node** slot = findDef(block, var);
			if(slot && *slot == phi) cacheDef(block, var, with);
		}
	}

	Node* Function::tryRemoveTrivialPhi(PhiNode* phi) {
		Node* same = nullptr;
		for(U32 i = 0, e = phi->getValueCount(); i < e; ++i) {
			Node* op = phi->getValue(i);
			if(op == phi || op == same) continue;
			if(same) return phi; // two distinct operands -> not trivial
			same = op;
		}
		if(!same) return phi; // no real operand yet, leave it

		List<PhiNode*> phiUsers;
		for(Node* u : phi->getUsers())
			if(u != phi && isa<PhiNode>(u)) phiUsers.push_back(cast<PhiNode>(u));

		replacePhiEverywhere(phi, same);

		for(PhiNode* pu : phiUsers) tryRemoveTrivialPhi(pu);
		return same;
	}

	void Function::ret(Node* value) {
		cur->finished = true;
		if(!cur->ctrl) return; // unreachable block
		List<Node*> ins{control(), mem()};
		if(value) ins.push_back(value);
		stop->addInput(make(Opcode::Return, ctrlTy(), ins));
	}

	B32 Function::isCleanFor(const void* pass) const {
		for(const auto& [p, v] : cleanAt)
			if(p == pass) return v == version;
		return false;
	}

	void Function::markCleanFor(const void* pass) {
		for(auto& [p, v] : cleanAt)
			if(p == pass) {
				v = version;
				return;
			}
		cleanAt.push_back({pass, version});
	}

	B32 Function::hasReturn() const {
		for(Node* n : *this)
			if(isa<ReturnNode>(n)) return true;
		return false;
	}

	B32 Function::isDeadNode(Node* n, B32 includeControl) const {
		B32 unused = !n->hasUsers() && !n->hasSideEffects() && (includeControl || !n->isCFG());
		B32 effect = isa<StoreNode>(n) || isa<CallNode>(n) || isa<AsmNode>(n);
		return (unused && n != start && n != stop) || (effect && !n->getControlInput());
	}

	void Function::eraseMarked(const List<U8>& mark) {
		U32 kept = 0;
		for(Node* n : nodes)
			if(!mark[n->getId()])
				nodes[kept++] = n;
			else if(debug)
				debug->retarget(n, nullptr);
		nodes.resize(kept);
	}

	void Function::eliminateDeadNodes(B32 includeControl) {
		if(!includeControl && deadFreeAt == version)
			return;											// unchanged since a sweep, which leaves no dead node
		List<U8> deadMark(nextId, 0); // id-indexed
		List<Node*> work(nodes.begin(), nodes.end());
		U32 count = 0;
		while(!work.empty()) {
			Node* n = work.back();
			work.pop_back();
			if(deadMark[n->getId()] || !isDeadNode(n, includeControl)) continue;
			deadMark[n->getId()] = 1;
			++count;
			for(U32 i = 0, e = n->getInputCount(); i < e; ++i)
				if(Node* in = n->getInput(i)) work.push_back(in);
			n->clearInputs();
		}
		if(count) {
			touch();
			eraseMarked(deadMark);
		}
		deadFreeAt = version;
	}

	List<U8> Function::reachableControl() const {
		List<U8> reach(nextId, 0);
		reach[start->getId()] = 1;
		List<Node*> stack;
		if(Node* e = start->projection(StartNode::controlProjIndex())) stack.push_back(e);
		while(!stack.empty()) {
			Node* n = stack.back();
			stack.pop_back();
			if(reach[n->getId()]) continue;
			reach[n->getId()] = 1;
			for(Node* u : n->getUsers()) {
				if(isControlNode(u))
					stack.push_back(u);
				else if((isa<CallNode>(u) || isa<AsmNode>(u)) && u->getControlInput() == n)
					if(Node* cp = u->projection(CallNode::controlProjIndex())) stack.push_back(cp);
			}
		}
		return reach;
	}

	// a live region drops its dead preds, so no live phi reads a dead value
	U32 Function::dropUnreachablePreds(const List<U8>& reach) {
		U32 dropped = 0;
		for(U32 i = stop->getInputCount(); i-- > 0;) {
			if(reach[stop->getInput(i)->getId()]) continue;
			stop->removeInput(i);
			++dropped;
		}
		for(Node* n : nodes) {
			RegionNode* r = dyn_cast<RegionNode>(n);
			if(!r || !reach[r->getId()]) continue;
			for(U32 i = r->getPredecessorCount(); i-- > 0;) {
				if(reach[r->getPredecessor(i)->getId()]) continue;
				r->removePredecessor(i);
				++dropped;
			}
		}
		return dropped;
	}

	void Function::pruneUnreachable() {
		List<U8> reach = reachableControl();
		dropUnreachablePreds(reach);
		Set<Node*> dead;
		List<Node*> work;
		for(Node* n : nodes) {
			B32 memoryOp = isa<LoadNode>(n) || isa<StoreNode>(n) || isa<CallNode>(n) || isa<AsmNode>(n);
			B32 unanchored = (memoryOp || isa<PhiNode>(n)) && !n->getControlInput();
			B32 deadControl = isControlNode(n) && n != stop && !reach[n->getId()];
			if(unanchored || deadControl) {
				dead.insert(n);
				work.push_back(n);
			}
		}
		while(!work.empty()) {
			Node* n = work.back();
			work.pop_back();
			for(Node* u : n->getUsers())
				if(dead.insert(u).second) work.push_back(u);
		}
		if(dead.empty()) return;
		List<U8> deadMark(nextId, 0);
		for(Node* n : dead) {
			n->clearInputs();
			deadMark[n->getId()] = 1;
		}
		eraseMarked(deadMark);
		touch();
	}

	void Function::removeNode(Node* n) {
		touch();
		if(debug) debug->retarget(n, nullptr);
		n->clearInputs();
		auto it = std::find(nodes.begin(), nodes.end(), n);
		if(it != nodes.end()) nodes.erase(it);
	}
} // namespace rat
