#include "parse/parser.h"

#include "parse/parser_detail.h"

namespace rat::cc {
	namespace detail {
		void addQualifier(CType& t, TokKind qual) {
			if(t.ptr >= 32) return;
			if(qual == TokKind::KwConst) setTopConst(t);
			if(qual == TokKind::KwVolatile) setTopVolatile(t);
			if(qual == TokKind::KwRestrict) setTopRestrict(t);
		}

		void addTopQualifiers(CType& t, const CType& quals) {
			if(t.ptr >= 32) return;
			t.quals |= quals.quals << t.ptr;
			t.vquals |= quals.vquals << t.ptr;
			t.rquals |= quals.rquals << t.ptr;
		}
	} // namespace detail

	// [ [qualifier]... * ]... [qualifier]...
	// const, volatile and restrict are kept, one bit per pointer level
	void Parser::parsePointers(CType& t) {
		for(;;) {
			while(detail::isTypeQualifier(peek().kind)) detail::addQualifier(t, advance().kind);
			if(!accept(TokKind::Star)) break;
			++t.ptr;
		}
	}

	// [cond-expr] ']'
	// a bound that is not a positive constant is kept as a VLA expr
	B32 Parser::parseArrayBound(DeclOp& op) {
		if(!check(TokKind::RBracket)) {
			Expr* e = parseConditional();
			if(!e) return false;
			op.bound = e;
			I64 n = 0;
			if(ConstEval(lay).evalInt(e, n) && n > 0) op.count = (U64)n;
		}
		return expect(TokKind::RBracket);
	}

	// a function parameter decays to a pointer, an array to a pointer to its element
	void Parser::adjustParamType(CType& t, const Expr** vlaBound) {
		if(vlaBound && isVlaType(t)) *vlaBound = t.array->countExpr;
		CType quals = isArrayType(t) ? t.array->quals : CType{};
		t = valueType(t);
		detail::addTopQualifiers(t, quals); // int p[const 2] is int *const p
	}

	// name [, name]... )
	B32 Parser::parseParamNames(FuncType* ft) {
		for(;;) {
			if(!check(TokKind::Identifier)) return fail(peek(), "expected parameter name");
			Token nameTok = advance();
			ft->params.push_back({arena.make<String>(lex.text(nameTok)), ctInt(), nameTok.offset});
			if(!accept(TokKind::Comma)) break;
		}
		return expect(TokKind::RParen);
	}

	// [ void | params ] ) | param-names
	// a bare name list is old style: the types follow in a declaration list before the body
	B32 Parser::parseParamTypeList(FuncType* ft) {
		if(accept(TokKind::RParen)) {
			ft->unprototyped = true;
			return true;
		}
		if(check(TokKind::KwVoid) && peek2().kind == TokKind::RParen) {
			advance(); // void
			advance(); // )
			return true;
		}
		if(check(TokKind::Identifier) && !startsType(peek())) {
			ft->oldStyle = true;
			return parseParamNames(ft);
		}
		pushScope(); // prototype scope, a later bound may name an earlier parameter
		B32 ok = parseParams(ft);
		protoScopes[ft] = {std::move(idents.scopes.back()),
											 std::move(enumTags.scopes.back()),
											 std::move(structTypes.scopes.back())};
		popScope();
		return ok;
	}

	// param [, param]... [, '...'] )
	// param: type-spec declarator
	B32 Parser::parseParams(FuncType* ft) {
		for(;;) {
			if(check(TokKind::Ellipsis)) {
				if(ft->params.empty()) return fail(peek(), "'...' must be preceded by a named parameter");
				advance();
				ft->isVarArgs = true;
				break;
			}
			Token pstart = peek();
			CType pt;
			if(!parseTypeSpec(pt)) return fail(peek(), "expected parameter type");
			if(!rejectStorage("a parameter", true)) return false;
			DeclResult r;
			if(!parseDeclarator(pt, r)) return false;
			if(isVoidType(r.type)) return fail(pstart, "'void' must be the only unnamed parameter");
			Param p{r.name, r.type, pstart.offset};
			adjustParamType(p.type, &p.vlaBound);
			ft->params.push_back(p);
			if(p.name) declare(*p.name, p.type);
			if(!accept(TokKind::Comma)) break;
		}
		return expect(TokKind::RParen);
	}

	// ( followed by * ( '[' noinline or a non-type name: a parenthesized declarator
	B32 Parser::looksLikeGroupingParen() {
		if(!check(TokKind::LParen)) return false;
		const Token& n = peek2();
		if(n.kind == TokKind::Star || n.kind == TokKind::LParen || n.kind == TokKind::LBracket)
			return true;
		if(n.kind == TokKind::KwNoinline) return true;
		return n.kind == TokKind::Identifier && !startsType(n);
	}

	// folds the ops onto base, innermost first
	CType Parser::applyDeclOps(CType base, const List<DeclOp>& ops) {
		CType b = base;
		for(const DeclOp& op : ops) {
			switch(op.kind) {
			case DeclOp::Kind::Pointer:
				detail::addTopQualifiers(b, op.pointers);
				b.ptr += op.pointers.ptr;
				break;
			case DeclOp::Kind::Array: {
				const ArrayType* arrayType =
						arena.make<ArrayType>(ArrayType{b, op.count, op.bound, op.pointers});
				b = CType{};
				b.array = arrayType;
				break;
			}
			case DeclOp::Kind::Func:
				op.func->ret = b;
				b = CType{};
				b.func = op.func;
				break;
			}
		}
		return b;
	}

	// [ '[' [ static | qualifier ]... [ * | cond-expr ] ']' | ( param-type-list | alignas | mode ]...
	// pushed onto ops innermost first
	B32 Parser::parseDeclaratorSuffixes(List<DeclOp>& ops, DeclResult& out) {
		List<DeclOp> sfx;
		for(;;) {
			if(accept(TokKind::LBracket)) {
				DeclOp op{DeclOp::Kind::Array};
				while(check(TokKind::KwStatic) || detail::isTypeQualifier(peek().kind))
					detail::addQualifier(op.pointers, advance().kind);
				if(check(TokKind::Star) && peek2().kind == TokKind::RBracket) advance(); // [*]
				if(!parseArrayBound(op)) return false;
				sfx.push_back(op);
			} else if(accept(TokKind::LParen)) {
				DeclOp op{DeclOp::Kind::Func, 0, nullptr, arena.make<FuncType>()};
				if(!parseParamTypeList(op.func)) return false;
				sfx.push_back(op);
			} else if(check(TokKind::KwAlignas)) {
				if(!acceptTrailingAlignas(out.align)) return false;
			} else if(check(TokKind::KwMode)) {
				if(!parseModeSpec(out.modeBytes)) return false;
			} else {
				break;
			}
		}
		ops.insert(ops.end(), sfx.rbegin(), sfx.rend());
		return true;
	}

	// [ ( declarator ) | name ] suffixes
	B32 Parser::parseDirectDeclarator(List<DeclOp>& ops, DeclResult& out) {
		List<DeclOp> inner;
		if(looksLikeGroupingParen()) {
			advance(); // (
			if(!parseDeclaratorOps(inner, out) || !expect(TokKind::RParen)) return false;
		} else if(check(TokKind::Identifier)) {
			Token nameTok = advance();
			out.name = arena.make<String>(lex.text(nameTok));
			out.offset = nameTok.offset;
		}
		if(!parseDeclaratorSuffixes(ops, out) || failed) return false;
		ops.insert(ops.end(), inner.begin(), inner.end());
		return true;
	}

	// [ [qualifier]... * ]... [qualifier]... direct-declarator
	B32 Parser::parseDeclaratorOps(List<DeclOp>& ops, DeclResult& out) {
		DepthScope scope(*this);
		if(!enterDepth()) return false;
		DeclOp op;
		parsePointers(op.pointers);
		const CType& p = op.pointers;
		if(p.ptr || p.quals || p.vquals || p.rquals) // no empty op, an old-style Func must stay last
			ops.push_back(op);
		return parseDirectDeclarator(ops, out);
	}

	// declarator-ops, resolved against base
	// an old-style name list is only allowed on the outermost function declarator of a definition
	B32 Parser::parseDeclarator(CType base, DeclResult& out) {
		List<DeclOp> ops;
		if(!parseDeclaratorOps(ops, out) || failed) return false;
		for(U32 i = 0; i < ops.size(); ++i) {
			B32 oldStyle = ops[i].kind == DeclOp::Kind::Func && ops[i].func->oldStyle;
			if(oldStyle && (i + 1 < ops.size() || !out.allowOldStyle))
				return fail(peek(), "parameter names (without types) in function declaration");
		}
		out.type = applyDeclOps(base, ops);
		return !out.modeBytes || applyMode(out.type, out.modeBytes);
	}

	void Parser::bindDeclarator(Declarator& d, const DeclResult& r) {
		d.name = r.name;
		d.offset = r.offset;
		d.align = r.align;
		d.type = r.type;
		if(isArrayType(d.type)) d.type = plainArray(d.type);
	}
} // namespace rat::cc
