#include "parse/parser.h"

namespace rat::cc {
	// . name | '[' const-expr [ '...' const-expr ] ']'
	B32 Parser::parseDesignator(Designator& cur) {
		if(accept(TokKind::Dot)) {
			if(!check(TokKind::Identifier))
				return fail(peek(), "expected a field name after '.'");
			Token id = advance();
			cur.isIndex = false;
			cur.field = arena.make<String>(lex.text(id));
			return true;
		}
		advance(); // '['
		Expr* ix = parseAssignment();
		I64 v = 0;
		if(!ix || !evalIntConst(ix, v) || v < 0)
			return fail(peek(), "array designator must be a non-negative integer constant");
		cur.isIndex = true;
		cur.index = v;
		if(accept(TokKind::Ellipsis)) {
			Expr* hi = parseAssignment();
			I64 hv = 0;
			if(!hi || !evalIntConst(hi, hv) || hv < v)
				return fail(peek(), "invalid range designator");
			cur.rangeEnd = hv;
		}
		return expect(TokKind::RBracket);
	}

	// designator... =
	B32 Parser::parseDesignation(Designator& des) {
		Designator* cur = &des;
		for(;;) {
			if(!parseDesignator(*cur))
				return false;
			if(!check(TokKind::Dot) && !check(TokKind::LBracket))
				break;
			Designator* nxt = arena.make<Designator>();
			nxt->isSet = true;
			cur->next = nxt;
			cur = nxt;
		}
		if(!expect(TokKind::Assign, "'=' after designator"))
			return false;
		des.isSet = true;
		return true;
	}

	// [designation] initializer
	B32 Parser::parseInitElement(Expr* list) {
		Designator des;
		if((check(TokKind::Dot) || check(TokKind::LBracket)) && !parseDesignation(des))
			return false;
		Expr* el = parseInitializer();
		if(!el)
			return false;
		list->args.push_back(el);
		list->designators.push_back(des);
		return true;
	}

	// { [ element [, element]... [,] ] } | assignment
	Expr* Parser::parseInitializer() {
		if(!check(TokKind::LBrace))
			return parseAssignment();
		Token lb = advance(); // {
		Expr* e = makeExpr(ExprKind::InitList, lb.offset);
		while(!check(TokKind::RBrace)) {
			if(!parseInitElement(e))
				return nullptr;
			if(!accept(TokKind::Comma))
				break;
		}
		if(!expect(TokKind::RBrace))
			return nullptr;
		return e;
	}

	// an integer constant expression, anything else is a diagnostic
	B32 Parser::evalIntConst(const Expr* e, I64& out) {
		if(ConstEval(lay).evalInt(e, out))
			return true;
		return fail(peek(), "expected an integer constant expression");
	}
} // namespace rat::cc
