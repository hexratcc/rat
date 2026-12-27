#include "pass/opt/inline.h"

#include "analysis/call_graph.h"
#include "ir/function.h"
#include "ir/node.h"
#include "ir/type.h"
#include "pass/opt/fold.h"
#include "target/target.h"

namespace rat {
	B32 InlinePass::isStartProj(const Function& callee, Node* n) {
		ProjNode* p = dyn_cast<ProjNode>(n);
		return p && p->getProducer() == callee.getStart();
	}

	Node* InlinePass::incomingForStartProj(CallNode* call, U32 startProjIdx) {
		if(startProjIdx == StartNode::controlProjIndex()) return call->getControl();
		if(startProjIdx == StartNode::memoryProjIndex()) return call->getMemory();
		U32 a = startProjIdx - StartNode::paramProjIndex(0);
		return a < call->getArgCount() ? call->getArg(a) : nullptr;
	}

	B32 InlinePass::isBodyNode(const Function& callee, Node* n) {
		return n != callee.getStart() && n != callee.getStop() && n->getOpcode() != Opcode::Return;
	}

	Node* InlinePass::mapped(Node* key) const {
		if(!key) return nullptr;
		U32 id = key->getId();
		return id < cloneMap.size() ? cloneMap[id] : nullptr;
	}

	Node* InlinePass::resolve(Node* n) const {
		Node* m = mapped(n);
		return m ? m : n;
	}

	B32 InlinePass::cloneBody(Function& caller, CallNode* call, Function& callee) {
		cloneMap.assign(callee.idBound(), nullptr);
		for(ProjNode* p : usersOfType<ProjNode>(callee.getStart())) {
			Node* incoming = incomingForStartProj(call, p->getIndex());
			if(!incoming) return false;
			cloneMap[p->getId()] = incoming;
		}

		// shallow-clone every body node
		for(Node* n : callee) {
			if(!isBodyNode(callee, n) || mapped(n)) continue;
			Node* c = n->cloneShell(caller);
			if(!c) return false;
			cloneMap[n->getId()] = c;
			if(CallNode* cc = dyn_cast<CallNode>(c)) worklist.push_back(cc);
		}
		return true;
	}

	// wire each clone's inputs through the map
	void InlinePass::wireClones(Function& callee) {
		for(Node* n : callee) {
			if(!isBodyNode(callee, n) || isStartProj(callee, n))
				continue; // seeded with an external value, nothing to wire
			Node* clone = mapped(n);
			if(!clone) continue;
			for(U32 i = 0, e = n->getInputCount(); i < e; ++i)
				clone->setInput(i, resolve(n->getInput(i)));
		}
	}

	// collect the callee's mapped return triples and merge them
	InlinePass::Merged InlinePass::mergeReturns(Function& caller, const Function& callee) {
		ctrls.clear();
		mems.clear();
		vals.clear();
		StopNode* stop = callee.getStop();
		for(U32 i = 0, e = stop ? stop->getInputCount() : 0; i < e; ++i) {
			ReturnNode* r = dyn_cast<ReturnNode>(stop->getInput(i));
			if(!r) continue;
			ctrls.push_back(resolve(r->getControl()));
			mems.push_back(resolve(r->getMemory()));
			if(r->hasValue()) vals.push_back(resolve(r->getValue()));
		}
		if(ctrls.empty()) return {nullptr, nullptr, nullptr};
		if(ctrls.size() == 1) return {ctrls[0], mems[0], vals.empty() ? nullptr : vals[0]};
		Node* reg = caller.make(Opcode::Region, caller.ctrlTy(), ctrls);
		mems.insert(mems.begin(), reg);
		Merged m{reg, caller.make(Opcode::Phi, caller.memTy(), mems), nullptr};
		if(callee.returnsValue() && vals.size() == ctrls.size()) {
			vals.insert(vals.begin(), reg);
			m.val = caller.make(Opcode::Phi, callee.getReturnType(), vals);
		}
		return m;
	}

	// redirect the call's projections onto the merged values, then drop the
	// projections and the call itself
	void InlinePass::replaceCall(Function& caller, CallNode* call, const Merged& m) {
		for(ProjNode* pn : usersOfType<ProjNode>(call)) {
			U32 idx = pn->getIndex();
			Node* repl = nullptr;
			if(idx == CallNode::controlProjIndex())
				repl = m.ctrl;
			else if(idx == CallNode::memoryProjIndex())
				repl = m.mem;
			else if(idx == CallNode::valueProjIndex())
				repl = m.val;
			if(repl) pn->replaceAllUsesWith(repl);
			caller.removeNode(pn);
		}
		caller.removeNode(call);
	}

	// the callee debug state moves under a new inlined scope of the caller, callee scope k maps to
	// scopeBase + k, loc l to locBase + l and var inst i to instBase + i
	void InlinePass::inlineDebug(Function& caller, CallNode* call, const Function& callee) {
		DebugBody& to = *caller.getDebug();
		const DebugBody& from = *callee.getDebug();
		U32 scopeBase = (U32)to.scopes.size();
		U32 locBase = (U32)to.locs.size() - 1;
		U32 instBase = (U32)to.vars.size();
		to.scopes.push_back({to.locs[call->getLoc()].scope, from.func, call->getLoc()});
		for(U32 k = 1; k < from.scopes.size(); ++k) {
			DebugScope s = from.scopes[k];
			s.parent += scopeBase;
			s.callLoc = s.callLoc ? locBase + s.callLoc : 0;
			to.scopes.push_back(s);
		}
		for(U32 l = 1; l < from.locs.size(); ++l)
			to.locs.push_back({from.locs[l].src, scopeBase + from.locs[l].scope});
		for(Node* n : callee)
			if(Node* c = mapped(n); c && n->getLoc() && !isStartProj(callee, n))
				c->setLoc(locBase + n->getLoc());
		for(DebugVarInst v : from.vars) {
			v.scope += scopeBase;
			v.slot = dyn_cast<AllocNode>(mapped(v.slot));
			to.vars.push_back(v);
		}
		// the clones carry the callee bindings, a constant may be erased or from another callee, it is
		// read for its value only
		for(const DebugBinding& b : from.bindings) {
			Node* value = isa<ConstantNode>(b.value) ? b.value : mapped(b.value);
			if(Node* anchor = mapped(b.anchor))
				to.bind(instBase + b.inst, value, anchor, mapped(b.after));
		}
	}

	// the store, call or asm that made mem, null when none did
	Node* InlinePass::lastEffect(Node* mem) {
		if(isa<StoreNode>(mem)) return mem;
		ProjNode* p = dyn_cast<ProjNode>(mem);
		Node* producer = p ? p->getProducer() : nullptr;
		if(isa<CallNode>(producer) || isa<AsmNode>(producer)) return producer;
		return nullptr;
	}

	// the callee epilogue frees its VLAs and allocas, so the inlined body gets a save and restore around
	// it, like in LLVM InlineFunction. Made before the clones, the save has the lower id and runs before
	// their stack ops on the same memory, see Schedule::addStackEdges
	Node* InlinePass::saveStack(Function& caller, CallNode* call, const Function& callee) {
		for(Node* n : callee) {
			if(!isa<StackAllocNode>(n)) continue;
			Node* ctrl = call->getControl();
			Node* mem = call->getMemory();
			Node* save = caller.make(Opcode::StackSave, caller.ptrTy(), {ctrl, mem});
			save->setLoc(call->getLoc());
			return save;
		}
		return nullptr;
	}

	B32 InlinePass::inlineCallSite(Function& caller, CallNode* call, Function& callee) {
		Node* save = saveStack(caller, call, callee);
		if(!cloneBody(caller, call, callee)) {
			if(save) caller.removeNode(save);
			return false;
		}
		if(caller.getDebug() && callee.getDebug()) inlineDebug(caller, call, callee);
		wireClones(callee);
		Merged m = mergeReturns(caller, callee);
		if(!m.ctrl) {
			if(save) caller.removeNode(save);
			return false; // callee never returns
		}
		// what came after the call comes after the callee effects
		if(DebugBody* dbg = caller.getDebug()) dbg->retarget(call, lastEffect(m.mem));
		if(save) {
			m.mem = caller.make(Opcode::StackRestore, caller.memTy(), {m.ctrl, m.mem, save});
			m.mem->setLoc(call->getLoc());
		}
		replaceCall(caller, call, m);
		return true;
	}

	B32 InlinePass::shouldInline(const Function& caller, CallNode* call, Function* callee) {
		if(!callee || callee == &caller) return false; // missing or directly recursive
		// va_start needs its own register save area
		if(callee->getAttrs().variadic) return false;
		if(callee->getAttrs().noInline) return false; // opted out via __attribute__((noinline))
		if(graph->isCyclic(callee)) return false;			// participates in a recursive cycle
		if(!callee->hasReturn()) return false;
		if(call->returnsValue() != callee->returnsValue()) return false;
		if(call->returnsValue()) {
			Type* valueType = call->getType()->getTupleElement(CallNode::valueProjIndex());
			if(valueType != callee->getReturnType()) return false;
		}
		if(call->getArgCount() != callee->getParamCount()) return false;
		for(U32 i = 0, e = call->getArgCount(); i < e; ++i)
			if(call->getArg(i)->getType() != callee->getParamType(i)) return false;
		if(graph->isCyclic(&caller) && frameBytes(*callee) > kRecursiveFrameBytes)
			return false; // each recursion level would carry the callee frame, see gcc large-stack-frame
		return true;
	}

	U32 InlinePass::frameBytes(const Function& callee) const {
		U32 bytes = 0;
		for(Node* n : callee)
			if(AllocNode* alloc = dyn_cast<AllocNode>(n))
				bytes += alloc->getAllocType()->byteSize(ptrBytes);
		return bytes;
	}

	B32 InlinePass::fitsBudget(CallNode* call, B32 cloned, const Function& callee) {
		U32 budget = kInlineNodeBudget;
		// a clone is a second copy of the callee body
		if(!cloned && graph->hasSingleCallSite(&callee)) budget = kSingleCallSiteBudget;
		U32 size = callee.size();
		if(size <= budget) return true;
		budget = std::max(budget, kDiscountedBudget);
		if(size > budget * kMaxDiscountRatio) return false;
		U32 deadNodes = deadNodeEstimate(call, callee);
		return deadNodes && size - deadNodes <= budget;
	}

	// callee nodes that die once the constant arguments fold
	U32 InlinePass::deadNodeEstimate(CallNode* call, const Function& callee) {
		estimates.assign(callee.idBound(), {});
		known.clear();
		dead.clear();
		for(ProjNode* p : usersOfType<ProjNode>(callee.getStart()))
			if(ConstantNode* c = dyn_cast<ConstantNode>(incomingForStartProj(call, p->getIndex())))
				setKnown(p, c->getValue());
		propagateConstants();
		killUntakenArms();
		killUnusedValues();
		return (U32)dead.size();
	}

	void InlinePass::setKnown(Node* n, I64 value) {
		estimates[n->getId()].known = true;
		estimates[n->getId()].value = value;
		known.push_back(n);
	}

	B32 InlinePass::knownConstant(Node* n, I64& value) const {
		if(ConstantNode* c = dyn_cast<ConstantNode>(n)) {
			value = c->getValue();
			return true;
		}
		value = estimates[n->getId()].value;
		return estimates[n->getId()].known;
	}

	// compares, binaries and conversions as fold evaluates them, pointers only by equality
	B32 InlinePass::evalConstant(Node* n, I64& value) const {
		Opcode op = n->getOpcode();
		if(!isCompareOpcode(op) && !isBinaryOpcode(op) && !isConvertOpcode(op)) return false;
		Node* lhs = n->getInput(0);
		Node* rhs = isConvertOpcode(op) ? nullptr : n->getInput(1);
		I64 a, b = 0;
		if(!knownConstant(lhs, a) || (rhs && !knownConstant(rhs, b))) return false;
		if(lhs->getType()->isPtr()) {
			if(op != Opcode::Eq && op != Opcode::Ne) return false;
			value = (a == b) == (op == Opcode::Eq);
			return true;
		}
		if(!n->getType()->isInt() || !lhs->getType()->isInt()) return false;
		if(rhs && !rhs->getType()->isInt()) return false;
		return evalConst(op, lhs->getType(), n->getType(), a, b, value);
	}

	void InlinePass::propagateConstants() {
		for(U32 i = 0; i < known.size(); ++i)
			for(Node* user : known[i]->getUsers()) {
				I64 value;
				if(!estimates[user->getId()].known && evalConstant(user, value)) setKnown(user, value);
			}
	}

	void InlinePass::markDead(Node* n) {
		if(estimates[n->getId()].dead) return;
		estimates[n->getId()].dead = true;
		dead.push_back(n);
	}

	B32 InlinePass::isDead(Node* n) const { return estimates[n->getId()].dead; }

	// a loop header is reached only through its entry, a merge through any predecessor
	B32 InlinePass::regionDies(Node* region) const {
		if(cast<RegionNode>(region)->isLoopHeader()) return isDead(region->getInput(0));
		for(U32 k = 0, e = region->getInputCount(); k < e; ++k)
			if(!isDead(region->getInput(k))) return false;
		return true;
	}

	// the untaken arm of an if on a known predicate dies with the nodes it controls
	void InlinePass::killUntakenArms() {
		for(Node* n : known) {
			U32 untaken = estimates[n->getId()].value != 0;
			for(IfNode* branch : usersOfType<IfNode>(n))
				if(Node* arm = branch->projection(untaken)) markDead(arm);
		}
		for(U32 i = 0; i < dead.size(); ++i)
			for(Node* user : dead[i]->getUsers()) {
				B32 controlled = user->getControlInput() == dead[i] || isa<ProjNode>(user);
				if(controlled || (isa<RegionNode>(user) && regionDies(user))) markDead(user);
			}
	}

	// like isDeadNode, a side effect or a control node stays without users
	void InlinePass::dropUse(Node* n) {
		if(!n || isDead(n)) return;
		if(++estimates[n->getId()].droppedUses < n->getUsers().size()) return;
		if(!n->isCFG() && !n->hasSideEffects()) markDead(n);
	}

	// a phi input on a dead predecessor of a live merge is no use
	void InlinePass::dropPhiInputs(Node* pred) {
		NodeSpan users = pred->getUsers();
		for(U32 u = 0; u < users.size(); ++u) {
			if(!isa<RegionNode>(users[u]) || isDead(users[u])) continue;
			U32 slot = pred->getUserSlot(u) + 1; // phi input 0 is the region
			for(PhiNode* phi : usersOfType<PhiNode>(users[u])) dropUse(phi->getInput(slot));
		}
	}

	// on a dead predecessor of a live merge, dropPhiInputs drops it
	B32 InlinePass::isDroppedPhiInput(Node* n, U32 k) const {
		if(!isa<PhiNode>(n) || k == 0) return false;
		Node* region = n->getInput(0);
		return !isDead(region) && isDead(region->getInput(k - 1));
	}

	// a value whose every user died dies too
	void InlinePass::killUnusedValues() {
		for(U32 i = 0; i < dead.size(); ++i) {
			for(U32 k = 0, e = dead[i]->getInputCount(); k < e; ++k)
				if(!isDroppedPhiInput(dead[i], k)) dropUse(dead[i]->getInput(k));
			dropPhiInputs(dead[i]);
		}
	}

	// the calls emitMathIntrinsic lowers to one instruction, see x86_lower_call.cpp
	B32 InlinePass::mathOpcode(const CallNode* call, Opcode& op) {
		const String& callee = call->getCallee();
		B32 isSqrt = callee == "sqrt" || callee == "sqrtf";
		B32 isAbs = callee == "fabs" || callee == "fabsf";
		B32 oneValue = call->getArgCount() == 1 && call->returnsValue();
		if((!isSqrt && !isAbs) || call->isIndirect() || !oneValue) return false;
		U32 width = callee.back() == 'f' ? 32 : 64;
		Type* type = call->getArg(0)->getType();
		const Type* valueType = call->getType()->getTupleElement(CallNode::valueProjIndex());
		if(!type->isFloat() || type->getFloatWidth() != width || valueType != type) return false;
		op = isSqrt ? Opcode::FSqrt : Opcode::FAbs;
		return true;
	}

	// a math call no inlining reaches becomes its pure node, so it leaves the memory chain
	B32 InlinePass::inlineMathCall(Function& caller, CallNode* call) {
		Opcode op;
		if(!mathOpcode(call, op) || graph->lookup(call->getCallee())) return false;
		Node* value = caller.unary(op, call->getArg(0));
		value->setLoc(call->getLoc());
		Node* mem = call->getMemory();
		if(DebugBody* dbg = caller.getDebug()) dbg->retarget(call, lastEffect(mem));
		replaceCall(caller, call, {call->getControl(), mem, value});
		return true;
	}

	U32 InlinePass::runOnFunction(Function& caller, const TargetInfo& target) {
		ptrBytes = target.getPointerSizeInBytes();
		U32 limit = caller.size() + kCallerGrowthBudget;
		worklist.clear();
		for(Node* n : caller)
			if(CallNode* c = dyn_cast<CallNode>(n)) worklist.push_back(c);

		// clones of inlined calls append to the worklist, so one scan inlines transitively
		U32 originalCalls = (U32)worklist.size();
		U32 count = 0;
		for(U32 i = 0; i < worklist.size() && count < kMaxInlinesPerFunction; ++i) {
			if(caller.size() > limit) break;
			CallNode* c = worklist[i];
			Function* callee = graph->lookup(c->getCallee());
			if(!shouldInline(caller, c, callee) || !fitsBudget(c, i >= originalCalls, *callee)) continue;
			if(inlineCallSite(caller, c, *callee)) ++count;
		}
		// a copy of the nodes, as a math call drops its nodes
		for(Node* n : List<Node*>(caller.begin(), caller.end()))
			if(CallNode* c = dyn_cast<CallNode>(n)) count += inlineMathCall(caller, c);
		if(count) caller.eliminateDeadNodes();
		return count;
	}
} // namespace rat
