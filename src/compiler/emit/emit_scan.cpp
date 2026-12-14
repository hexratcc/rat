#include "emit/emit.h"

namespace rat::cc {
	namespace detail {
		B32 walkExprChildren(AstWalk& w, const Expr* e) {
			switch(e->kind) {
			case ExprKind::Unary:
				return walkExpr(w, e->unary.operand);
			case ExprKind::Binary:
				return walkExpr(w, e->binary.lhs) && walkExpr(w, e->binary.rhs);
			case ExprKind::Ternary:
				if(!walkExpr(w, e->ternary.cond) || !walkExpr(w, e->ternary.whenTrue))
					return false;
				return walkExpr(w, e->ternary.whenFalse);
			case ExprKind::Comma:
				return walkExpr(w, e->comma.lhs) && walkExpr(w, e->comma.rhs);
			case ExprKind::Cast:
				return walkExpr(w, e->cast.operand);
			case ExprKind::Sizeof:
				return !w.sizeofOperand || walkExpr(w, e->sizeOf.operand);
			case ExprKind::AlignOf:
				return !w.alignOfOperand || walkExpr(w, e->sizeOf.operand);
			case ExprKind::Member:
				return walkExpr(w, e->member.base);
			case ExprKind::Call:
				return walkExpr(w, e->call.target);
			case ExprKind::VaArg:
				return walkExpr(w, e->vaArg.ap);
			case ExprKind::CompoundLit:
				return !w.compoundLitInit || walkExpr(w, e->compound.init);
			case ExprKind::StmtExpr:
				return !w.stmtExprBody || walkStmt(w, e->stmtExpr.body);
			default:
				return true;
			}
		}

		// args holds the call arguments and the initializer-list elements. It is
		// empty for every other kind, so it is walked last for all of them.
		B32 walkExpr(AstWalk& w, const Expr* e) {
			if(!e)
				return true;
			if(!w.onExpr(e))
				return false;
			if(!walkExprChildren(w, e))
				return false;
			for(const Expr* a : e->args)
				if(!walkExpr(w, a))
					return false;
			return true;
		}

		B32 walkStmtChildren(AstWalk& w, const Stmt* s) {
			switch(s->kind) {
			case StmtKind::Compound:
				for(const Stmt* child : s->body)
					if(!walkStmt(w, child))
						return false;
				return true;
			case StmtKind::Decl:
				if(!w.exprChildren)
					return true;
				for(const Declarator& d : s->decls)
					if(!walkExpr(w, d.init))
						return false;
				return true;
			case StmtKind::If:
				if(w.exprChildren && !walkExpr(w, s->expr))
					return false;
				return walkStmt(w, s->thenBody) && walkStmt(w, s->elseBody);
			case StmtKind::Switch:
				if(!w.nestedSwitch)
					return true;
				[[fallthrough]];
			case StmtKind::While:
			case StmtKind::DoWhile:
			case StmtKind::Case:
				if(w.exprChildren && !walkExpr(w, s->expr))
					return false;
				return walkStmt(w, s->thenBody);
			case StmtKind::For:
				if(w.forInit && !walkStmt(w, s->forInit))
					return false;
				if(w.exprChildren && (!walkExpr(w, s->expr) || !walkExpr(w, s->forPost)))
					return false;
				return walkStmt(w, s->thenBody);
			case StmtKind::Label:
			case StmtKind::Default:
				return walkStmt(w, s->thenBody);
			case StmtKind::Return:
			case StmtKind::Expr:
				return !w.exprChildren || walkExpr(w, s->expr);
			default:
				return true;
			}
		}

		B32 walkStmt(AstWalk& w, const Stmt* s) {
			if(!s)
				return true;
			if(!w.onStmt(s))
				return false;
			B32 ok = walkStmtChildren(w, s);
			w.afterStmt(s);
			return ok;
		}

		// &x, and the win64 va_list builtins, force x into memory
		struct AddrTakenWalk final : AstWalk {
			AddrTakenWalk(Set<String>& vars, B32 win64Va)
			: memVars(vars),
				win64VaList(win64Va) {
				compoundLitInit = true;
				stmtExprBody = true;
				exprChildren = true;
				nestedSwitch = true;
				forInit = true;
			}
			B32 onExpr(const Expr* e) override;
			void noteVaBuiltin(const Expr* e);
			Set<String>& memVars;
			B32 win64VaList;
		};

		void AddrTakenWalk::noteVaBuiltin(const Expr* e) {
			if(!win64VaList || !e->call.callee || e->args.empty() || e->args[0]->kind != ExprKind::Ident)
				return;
			const String& b = *e->call.callee;
			if(b == "__builtin_va_start" || b == "__builtin_va_end" || b == "__builtin_va_copy")
				memVars.insert(*e->args[0]->ident.name);
		}

		B32 AddrTakenWalk::onExpr(const Expr* e) {
			switch(e->kind) {
			case ExprKind::Unary:
				if(e->unary.op == ExprOp::Addr && e->unary.operand->kind == ExprKind::Ident)
					memVars.insert(*e->unary.operand->ident.name);
				return true;
			case ExprKind::Call:
				noteVaBuiltin(e);
				return true;
			case ExprKind::VaArg:
				if(win64VaList && e->vaArg.ap->kind == ExprKind::Ident)
					memVars.insert(*e->vaArg.ap->ident.name);
				return true;
			default:
				return true;
			}
		}

		struct LabelWalkBase : AstWalk {
			LabelWalkBase() {
				sizeofOperand = true;
				alignOfOperand = true;
				stmtExprBody = true;
				exprChildren = true;
				nestedSwitch = true;
				forInit = true;
			}
		};

		struct LabelBlockWalk final : LabelWalkBase {
			LabelBlockWalk(Function& func, Map<String, Label>& all)
			: fn(func),
				labels(all) {}
			B32 onStmt(const Stmt* s) override;
			Function& fn;
			Map<String, Label>& labels;
		};

		B32 LabelBlockWalk::onStmt(const Stmt* s) {
			if(s->kind == StmtKind::Label && !labels.count(*s->label))
				labels[*s->label].block = fn.createLoopHeader("label." + *s->label);
			return true;
		}

		struct HasLabelWalk final : LabelWalkBase {
			B32 onStmt(const Stmt* s) override { return s->kind != StmtKind::Label; }
		};

		// a label or case can enter the block past its mark
		struct EnterPastMarkWalk final : LabelWalkBase {
			B32 onStmt(const Stmt* s) override {
				return s->kind != StmtKind::Label && s->kind != StmtKind::Case &&
							 s->kind != StmtKind::Default;
			}
		};

		struct LabelNamesWalk final : LabelWalkBase {
			explicit LabelNamesWalk(Set<String>& all)
			: names(all) {}
			B32 onStmt(const Stmt* s) override;
			Set<String>& names;
		};

		B32 LabelNamesWalk::onStmt(const Stmt* s) {
			if(s->kind == StmtKind::Label)
				names.insert(*s->label);
			return true;
		}

		struct RefersToWalk final : AstWalk {
			explicit RefersToWalk(const String& n)
			: name(n) {
				sizeofOperand = true;
				compoundLitInit = true;
			}
			B32 onExpr(const Expr* e) override;
			const String& name;
		};

		B32 RefersToWalk::onExpr(const Expr* e) {
			if(e->kind != ExprKind::Ident)
				return true;
			return !e->ident.name || *e->ident.name != name;
		}

		struct HasSwitchCaseWalk final : AstWalk {
			B32 onStmt(const Stmt* s) override {
				return s->kind != StmtKind::Case && s->kind != StmtKind::Default;
			}
		};

		struct SwitchCaseWalk final : AstWalk {
			SwitchCaseWalk(List<const Stmt*>& list, const Stmt*& defStmt)
			: cases(list),
				def(defStmt) {}
			B32 onStmt(const Stmt* s) override;
			List<const Stmt*>& cases;
			const Stmt*& def;
		};

		B32 SwitchCaseWalk::onStmt(const Stmt* s) {
			if(s->kind == StmtKind::Case)
				cases.push_back(s);
			else if(s->kind == StmtKind::Default)
				def = s;
			return true;
		}

		// declarations with an open array bound in scope, outer first
		using DeclScope = List<const Declarator*>;

		// a case or default label, the switch jumps from atSwitch to atLabel
		struct CaseScopes {
			const Stmt* label;
			DeclScope atSwitch;
			DeclScope atLabel;
		};

		// the scope at each goto, label and case, for checkVmJumps
		struct VmJumpWalk final : LabelWalkBase {
			B32 onStmt(const Stmt* s) override;
			void afterStmt(const Stmt* s) override;
			DeclScope scope;
			List<U32> marks;					// scope size where each open statement began
			List<DeclScope> switches; // scope at each open switch
			Map<String, DeclScope> labels;
			List<Pair<const Stmt*, DeclScope>> gotos;
			List<CaseScopes> cases;
		};

		B32 VmJumpWalk::onStmt(const Stmt* s) {
			switch(s->kind) {
			case StmtKind::Decl:
				for(const Declarator& d : s->decls)
					if(hasUnfoldedDim(d.type))
						scope.push_back(&d);
				return true; // in scope to the end of the enclosing block
			case StmtKind::Switch:
				switches.push_back(scope);
				break;
			case StmtKind::Case:
			case StmtKind::Default:
				if(!switches.empty())
					cases.push_back({s, switches.back(), scope});
				return true; // a label opens no scope, its statement may be a declaration
			case StmtKind::Label:
				labels.try_emplace(*s->label, scope);
				return true;
			case StmtKind::Goto:
				gotos.push_back({s, scope});
				break;
			default:
				break;
			}
			marks.push_back((U32)scope.size());
			return true;
		}

		void VmJumpWalk::afterStmt(const Stmt* s) {
			if(s->kind == StmtKind::Decl || isLabeledStmt(s))
				return;
			scope.resize(marks.back());
			marks.pop_back();
			if(s->kind == StmtKind::Switch)
				switches.pop_back();
		}
	} // namespace detail

	void Emitter::collectAddrTaken(const Stmt* s) {
		detail::AddrTakenWalk w(func.addrTaken, lay.win64VaList);
		detail::walkStmt(w, s);
	}

	void Emitter::collectLabels(Function& fn, const Stmt* s) {
		detail::LabelBlockWalk w(fn, func.labels);
		detail::walkStmt(w, s);
	}

	B32 Emitter::checkVmJumps(const Stmt* s) {
		detail::VmJumpWalk w;
		detail::walkStmt(w, s);
		for(const auto& [label, atSwitch, atLabel] : w.cases) {
			if(!entersVmScope(atSwitch, atLabel))
				continue;
			diag.offset = label->offset;
			return diag.fail("switch jumps into scope of identifier with variably modified type");
		}
		for(const auto& [jump, from] : w.gotos) {
			auto target = w.labels.find(*jump->label);
			if(target == w.labels.end() || !entersVmScope(from, target->second))
				continue;
			diag.offset = jump->offset;
			return diag.fail("jump into scope of identifier with variably modified type");
		}
		return true;
	}

	// to has a variably modified declaration that from has not
	B32 Emitter::entersVmScope(const List<const Declarator*>& from,
														 const List<const Declarator*>& to) {
		U32 shared = 0;
		while(shared < from.size() && shared < to.size() && from[shared] == to[shared])
			++shared;
		for(U32 i = shared; i < to.size(); ++i)
			if(isVariablyModified(to[i]->type))
				return true;
		return false;
	}

	B32 Emitter::containsLabel(const Stmt* s) {
		detail::HasLabelWalk w;
		return !detail::walkStmt(w, s);
	}

	B32 Emitter::gotoMayRestoreTo(const Stmt* block) {
		detail::EnterPastMarkWalk w;
		return detail::walkStmt(w, block);
	}

	const Set<String>& Emitter::labelsIn(const Stmt* block) {
		auto [it, added] = func.blockLabels.try_emplace(block);
		if(added) {
			detail::LabelNamesWalk w(it->second);
			detail::walkStmt(w, block);
		}
		return it->second;
	}

	B32 Emitter::containsSwitchCase(const Stmt* s) {
		detail::HasSwitchCaseWalk w;
		return !detail::walkStmt(w, s);
	}

	void Emitter::collectSwitchCases(const Stmt* s, List<const Stmt*>& cases, const Stmt*& def) {
		detail::SwitchCaseWalk w(cases, def);
		detail::walkStmt(w, s);
	}

	B32 Emitter::exprRefersTo(const Expr* e, const String& name) const {
		detail::RefersToWalk w(name);
		return !detail::walkExpr(w, e);
	}
} // namespace rat::cc
