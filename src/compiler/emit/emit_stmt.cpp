#include "emit/emit.h"

namespace rat::cc {
	B32 Emitter::emitCondBranch(Function& fn, const Expr* e, Block* trueB, Block* falseB) {
		B32 isAnd = e->kind == ExprKind::Binary && e->binary.op == ExprOp::LogAnd;
		B32 isOr = e->kind == ExprKind::Binary && e->binary.op == ExprOp::LogOr;
		if(isAnd || isOr) {
			Block* rhsB = fn.createBlock(isAnd ? "and.rhs" : "or.rhs");
			Block* lhsTrueB = isAnd ? rhsB : trueB;
			Block* lhsFalseB = isAnd ? falseB : rhsB;
			if(!emitCondBranch(fn, e->binary.lhs, lhsTrueB, lhsFalseB)) return false;
			fn.enterBlock(rhsB);
			return emitCondBranch(fn, e->binary.rhs, trueB, falseB);
		}
		if(e->kind == ExprKind::Unary && e->unary.op == ExprOp::Not)
			return emitCondBranch(fn, e->unary.operand, falseB, trueB);
		Value v = emitExpr(fn, e);
		if(!v.node) return false;
		fn.jumpif(toBool(fn, v), trueB);
		fn.jmp(falseB);
		return true;
	}

	B32 Emitter::emitIf(Function& fn, const Stmt* s) {
		Block* thenB = fn.createBlock("if.then");
		Block* elseB = nullptr;
		if(s->elseBody) elseB = fn.createBlock("if.else");
		Block* endB = fn.createBlock("if.end");
		B32 reaches = !elseB;

		if(!emitCondBranch(fn, s->expr, thenB, elseB ? elseB : endB)) return false;

		fn.enterBlock(thenB);
		if(!emitStmt(fn, s->thenBody)) return false;
		if(!fn.blockFinished()) {
			fn.jmp(endB);
			reaches = true;
		}

		if(elseB) {
			fn.enterBlock(elseB);
			if(!emitStmt(fn, s->elseBody)) return false;
			if(!fn.blockFinished()) {
				fn.jmp(endB);
				reaches = true;
			}
		}

		fn.seal(endB);
		if(reaches) fn.setInsertBlock(endB);
		return true;
	}

	B32 Emitter::emitWhile(Function& fn, const Stmt* s) {
		Block* header = fn.createLoopHeader("while.header");
		Block* bodyB = fn.createBlock("while.body");
		Block* exitB = fn.createBlock("while.exit");

		fn.jmp(header);
		fn.setInsertBlock(header);
		if(!emitCondBranch(fn, s->expr, bodyB, exitB)) return false;

		fn.enterBlock(bodyB);
		LoopFrame frame{exitB, header, true, false, func.vlaSaves.size()};
		if(!emitLoopBody(fn, s->thenBody, frame, header)) return false;

		fn.seal(header);
		fn.enterBlock(exitB);
		return true;
	}

	// the body under frame, frame comes back with what break set
	// a switch body that falls out reaches the exit too
	B32 Emitter::emitLoopBody(Function& fn, const Stmt* body, LoopFrame& frame, Block* next) {
		func.loops.push_back(frame);
		B32 ok = emitStmt(fn, body);
		frame = func.loops.back();
		func.loops.pop_back();
		if(ok && !fn.blockFinished()) {
			fn.jmp(next);
			frame.exitReachable |= next == frame.breakBlock;
		}
		return ok;
	}

	B32 Emitter::emitDoWhile(Function& fn, const Stmt* s) {
		Block* bodyB = fn.createLoopHeader("do.body");
		Block* condB = fn.createBlock("do.cond");
		Block* exitB = fn.createBlock("do.exit");

		fn.jmp(bodyB);
		fn.setInsertBlock(bodyB);
		LoopFrame frame{exitB, condB, true, false, func.vlaSaves.size()};
		if(!emitLoopBody(fn, s->thenBody, frame, condB)) return false;

		fn.enterBlock(condB);
		debugSetLoc(fn, s->expr->offset);
		if(!emitCondBranch(fn, s->expr, bodyB, exitB)) return false;

		fn.seal(bodyB);
		fn.enterBlock(exitB);
		return true;
	}

	B32 Emitter::emitFor(Function& fn, const Stmt* s) {
		func.scopes.push();
		U64 outerVlas = func.vlaSaves.size();
		U32 outerScope = debugEnterScope(fn, s);
		B32 ok = emitForScoped(fn, s);
		closeScope(fn, outerVlas);
		dbg.scope = outerScope;
		return ok;
	}

	B32 Emitter::emitForScoped(Function& fn, const Stmt* s) {
		if(s->forInit && !emitStmt(fn, s->forInit)) return false;

		Block* header = fn.createLoopHeader("for.header");
		Block* bodyB = fn.createBlock("for.body");
		Block* postB = fn.createBlock("for.post");
		Block* exitB = fn.createBlock("for.exit");

		fn.jmp(header);
		fn.setInsertBlock(header);
		B32 exitReachable = false;
		if(s->expr) {
			if(!emitCondBranch(fn, s->expr, bodyB, exitB)) return false;
			exitReachable = true;
		} else {
			fn.jmp(bodyB);
		}

		fn.enterBlock(bodyB);
		LoopFrame frame{exitB, postB, exitReachable, false, func.vlaSaves.size()};
		if(!emitLoopBody(fn, s->thenBody, frame, postB)) return false;

		fn.enterBlock(postB);
		if(s->forPost) debugSetLoc(fn, s->forPost->offset); // not the last body line
		if(s->forPost && !emitExpr(fn, s->forPost).node) return false;
		if(!fn.blockFinished()) fn.jmp(header);

		fn.seal(header);
		fn.seal(exitB);
		if(frame.exitReachable) fn.setInsertBlock(exitB);
		return true;
	}

	B32 Emitter::emitSwitch(Function& fn, const Stmt* s) {
		Value ctrl = emitExpr(fn, s->expr);
		if(!ctrl.node) return false;
		if(!isInteger(ctrl.type))
			return diag.fail("switch controlling expression must have integer type");
		CType ct = promote(ctrl.type);
		Node* val = convert(fn, ctrl.node, ctrl.type, ct);

		const Stmt* body = s->thenBody;
		if(body->kind != StmtKind::Compound) return diag.fail("switch body must be a block");

		Block* exitB = fn.createBlock("switch.exit");
		List<const Stmt*> caseStmts;
		const Stmt* defaultStmt = nullptr;
		collectSwitchCases(body, caseStmts, defaultStmt);

		Map<const Stmt*, Block*> blocks;
		U64 bias = ct.isUnsigned() ? 0 : 1ull << 63; // keys order like the values
		List<Pair<U64, Block*>> keyed;
		for(const Stmt* c : caseStmts) {
			I64 v;
			if(!folder.evalInt(c->expr, v))
				return diag.fail("case label is not an integer constant expression");
			U64 key = (U64)folder.wrapTo(v, ct) ^ bias; // a label converts to the promoted type
			for(const auto& [seenKey, block] : keyed)
				if(seenKey == key) return diag.fail("duplicate case value in switch");
			Block* caseB = fn.createBlock("switch.case");
			keyed.push_back({key, caseB});
			blocks[c] = caseB;
		}
		Block* defaultBlock = exitB;
		if(defaultStmt) {
			defaultBlock = fn.createBlock("switch.default");
			blocks[defaultStmt] = defaultBlock;
		}

		CaseSet cs{val, ct, {}, {}, defaultBlock};
		std::sort(keyed.begin(), keyed.end()); // keys are unique
		for(const auto& [key, block] : keyed) {
			cs.values.push_back((I64)(key ^ bias));
			cs.blocks.push_back(block);
		}
		// a table jump mispredicts in hot loops, so a switch inside a loop stays a compare tree
		B32 inLoop = false;
		for(const LoopFrame& lf : func.loops) inLoop |= !lf.isSwitch;
		if(inLoop || !emitCaseTable(fn, cs)) emitCaseTree(fn, cs, 0, (U32)cs.values.size());
		func.switches.push_back(std::move(blocks));
		// without a default the dispatch jumps to exit
		LoopFrame frame{exitB, nullptr, !defaultStmt, true, func.vlaSaves.size()};
		B32 ok = emitLoopBody(fn, body, frame, exitB);
		func.switches.pop_back();
		if(!ok) return false;

		fn.seal(exitB);
		if(frame.exitReachable) fn.setInsertBlock(exitB);
		return true;
	}

	B32 Emitter::emitCaseTable(Function& fn, const CaseSet& cs) {
		U32 n = (U32)cs.values.size();
		if(n < 6) return false;
		I64 minV = cs.values[0];
		U64 range = (U64)cs.values[n - 1] - (U64)minV; // a full 64 bit span wraps to 0
		if(range >= 512 || range >= 4ull * n) return false;
		U64 span = range + 1;
		Type* selTy = irType(cs.ct);
		Type* i64t = mod.getInt(64);
		Node* idx = fn.binary(Opcode::Sub, cs.val, fn.constInt(selTy, minV));
		Node* idx64 = idx;
		if(cs.ct.bits < 64) idx64 = fn.zext(idx, i64t);
		Block* tableB = fn.createBlock("switch.table");
		fn.jumpif(fn.compare(Opcode::Ult, idx64, fn.constInt(i64t, (I64)span)), tableB);
		fn.jmp(cs.miss);
		fn.enterBlock(tableB);

		List<Block*> slotTarget(span, cs.miss);
		for(U32 i = 0; i < n; ++i) slotTarget[(U64)cs.values[i] - (U64)minV] = cs.blocks[i];
		List<Block*> edges;
		edges.reserve(span);
		for(U64 sl = 0; sl < span; ++sl) edges.push_back(fn.createBlock("switch.slot"));
		fn.switchJump(idx64, edges);
		for(U64 sl = 0; sl < span; ++sl) {
			fn.enterBlock(edges[sl]);
			fn.jmp(slotTarget[sl]);
		}
		return true;
	}

	void Emitter::emitCaseTree(Function& fn, const CaseSet& cs, U32 lo, U32 hi) {
		constexpr U32 kLinearMax = 4;
		if(hi - lo <= kLinearMax) {
			for(U32 i = lo; i < hi; ++i)
				fn.jumpif(fn.eq(cs.val, fn.constInt(irType(cs.ct), cs.values[i])), cs.blocks[i]);
			fn.jmp(cs.miss);
			return;
		}
		U32 mid = lo + (hi - lo) / 2;
		Block* ltB = fn.createBlock("switch.lt");
		Node* pivot = fn.constInt(irType(cs.ct), cs.values[mid]);
		Opcode lessOp = cs.ct.isUnsigned() ? Opcode::Ult : Opcode::Slt;
		fn.jumpif(fn.compare(lessOp, cs.val, pivot), ltB);
		emitCaseTree(fn, cs, mid, hi); // fallthrough side, val >= pivot
		fn.enterBlock(ltB);
		emitCaseTree(fn, cs, lo, mid);
	}

	// an array bound in t is not a constant, also behind pointers
	B32 Emitter::isVariablyModified(CType t) {
		DryRunDiag dryRun(diag);
		I64 count;
		for(const ArrayType* dim = t.array; dim != nullptr; dim = dim->elem.array)
			if(dim->count == 0 && dim->countExpr && !folder.evalInt(dim->countExpr, count)) return true;
		return false;
	}

	// frees all VLAs but the first openVlas, one by one as keepAllocas can drop a restore
	void Emitter::restoreStack(Function& fn, U64 openVlas) {
		if(fn.blockFinished()) return;
		for(U64 i = func.vlaSaves.size(); i > openVlas; --i)
			fn.stackRestore(func.vlaSaves[i - 1].second);
	}

	void Emitter::closeScope(Function& fn, U64 openVlas) {
		restoreStack(fn, openVlas);
		func.vlaSaves.resize(openVlas);
		func.scopes.pop();
	}

	// an alloca lives until the return, so the VLAs in scope at it are not freed either
	void Emitter::keepAllocas(Function& fn) {
		for(Node* save : func.keptSaves)
			for(StackRestoreNode* restore : usersOfType<StackRestoreNode>(save)) {
				restore->replaceAllUsesWith(restore->getMemory());
				fn.removeNode(restore);
			}
	}

	B32 Emitter::emitCompound(Function& fn, const Stmt* s) {
		func.scopes.push();
		U64 outerVlas = func.vlaSaves.size();
		U32 outerScope = debugEnterScope(fn, s);
		for(const Stmt* child : s->body)
			if(!emitBlockItem(fn, child)) return false;
		closeScope(fn, outerVlas);
		dbg.scope = outerScope;
		return true;
	}

	B32 Emitter::emitBlockItem(Function& fn, const Stmt* item) {
		B32 unreachable = fn.blockFinished() && !detail::isLabeledStmt(item);
		B32 inSwitch = !func.switches.empty();
		if(unreachable && !containsLabel(item) && !(inSwitch && containsSwitchCase(item))) {
			if(item->kind != StmtKind::Decl) return true;
			// a loop header has control, the bound of a VLA can hold a call or a loop
			fn.enterBlock(fn.createLoopHeader("dead"));
			return emitDecls(fn, item, false);
		}
		if(unreachable) fn.enterBlock(fn.createBlock("dead"));
		return emitStmt(fn, item);
	}

	B32 Emitter::emitCaseLabel(Function& fn, const Stmt* s) {
		Block* lbl = nullptr;
		if(!func.switches.empty()) {
			auto it = func.switches.back().find(s);
			if(it != func.switches.back().end()) lbl = it->second;
		}
		if(!lbl) return diag.fail("'case'/'default' label not within a switch");
		if(!fn.blockFinished()) fn.jmp(lbl);
		fn.enterBlock(lbl);
		return emitStmt(fn, s->thenBody);
	}

	B32 Emitter::emitStmt(Function& fn, const Stmt* s) {
		diag.offset = s->offset;
		debugSetLoc(fn, s->offset);
		switch(s->kind) {
		case StmtKind::Compound: return emitCompound(fn, s);
		case StmtKind::Decl: return emitDecls(fn, s, true);
		case StmtKind::If: return emitIf(fn, s);
		case StmtKind::While: return emitWhile(fn, s);
		case StmtKind::DoWhile: return emitDoWhile(fn, s);
		case StmtKind::For: return emitFor(fn, s);
		case StmtKind::Switch: return emitSwitch(fn, s);
		case StmtKind::Case:
		case StmtKind::Default: return emitCaseLabel(fn, s);
		case StmtKind::Break:
			if(func.loops.empty()) return diag.fail("'break' statement not in a loop or switch");
			func.loops.back().exitReachable = true;
			restoreStack(fn, func.loops.back().openVlas);
			fn.jmp(func.loops.back().breakBlock);
			return true;
		case StmtKind::Continue:
			for(auto it = func.loops.rbegin(); it != func.loops.rend(); ++it) {
				if(it->isSwitch) continue;
				restoreStack(fn, it->openVlas);
				fn.jmp(it->continueBlock);
				return true;
			}
			return diag.fail("'continue' statement not in a loop");
		case StmtKind::Return: return emitReturn(fn, s->expr);
		case StmtKind::Expr: return emitExpr(fn, s->expr).node != nullptr;
		case StmtKind::Empty: return true;
		case StmtKind::Label: return enterLabel(fn, s) && emitStmt(fn, s->thenBody);
		case StmtKind::Goto: return emitGoto(fn, s);
		case StmtKind::Asm: fn.inlineAsm(String(), {}); return true;
		}
		return diag.fail("unsupported statement");
	}

	B32 Emitter::emitReturn(Function& fn, const Expr* value) {
		Value v;
		if(value) {
			v = emitExpr(fn, value);
			if(!v.node) return false;
		}
		if(func.sretSlot) {
			if(v.node) {
				if(isComplexType(func.returnType)) {
					storeComplex(fn, func.sretSlot, func.returnType, v);
				} else if(!isStruct(v.type) || v.type.strukt != func.returnType.strukt) {
					return diag.fail("invalid return value for a struct/union function");
				} else {
					emitMemCopy(fn, func.sretSlot, v.node, func.returnType.strukt->size);
				}
			}
			fn.ret(func.sretSlot);
			return true;
		}
		if(isVoidType(func.returnType)) {
			if(v.node && !isVoidType(v.type))
				return diag.fail("return with a value in a function returning void");
			fn.ret(nullptr);
			return true;
		}
		if(v.node)
			fn.ret(convert(fn, v.node, v.type, func.returnType));
		else
			fn.ret(fn.constInt(irType(func.returnType), 0));
		return true;
	}

	B32 Emitter::enterLabel(Function& fn, const Stmt* s) {
		auto it = func.labels.find(*s->label);
		if(it == func.labels.end())
			return diag.fail("internal: missing block for label '" + *s->label + "'");
		Block* lbl = it->second.block;
		if(!fn.blockFinished()) fn.jmp(lbl);
		fn.setInsertBlock(lbl);
		return true;
	}

	B32 Emitter::emitGoto(Function& fn, const Stmt* s) {
		auto it = func.labels.find(*s->label);
		if(it == func.labels.end()) return diag.fail("use of undeclared label '" + *s->label + "'");
		U64 openVlas = 0; // at the label
		for(const Declarator* d : it->second.vmScope)
			if(openVlas < func.vlaSaves.size() && func.vlaSaves[openVlas].first == d) ++openVlas;
		restoreStack(fn, openVlas);
		fn.jmp(it->second.block);
		return true;
	}

	namespace detail {
		B32 isLabeledStmt(const Stmt* s) {
			StmtKind kind = s->kind;
			return kind == StmtKind::Label || kind == StmtKind::Case || kind == StmtKind::Default;
		}
	} // namespace detail
} // namespace rat::cc
