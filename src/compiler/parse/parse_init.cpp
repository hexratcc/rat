#include "parse/parser.h"

#include "parse/parser_detail.h"

namespace rat::cc {
	namespace detail {
		B32 fillsOneElem(CType elem, const Expr* item) {
			if(!isArrayType(elem) && !isStruct(elem)) return true;
			if(item->kind == ExprKind::InitList) return true;
			return item->kind == ExprKind::StrLit && isArrayType(elem) &&
						 takesWholeString(arrayElem(elem));
		}

		// 0 when brace elision or a nested designator sets the bound, the emitter counts those
		U64 initArrayCount(CType elem, const Expr* init) {
			const Expr* str = init;
			if(init->kind == ExprKind::InitList && init->args.size() == 1 && !init->designators[0].isSet)
				str = init->args[0];
			if(str->kind == ExprKind::StrLit && takesWholeString(elem)) return stringElemCount(str);
			if(init->kind != ExprKind::InitList) return 0;
			U64 next = 0;
			U64 count = 0;
			for(U32 i = 0; i < init->args.size(); ++i) {
				const Designator& des = init->designators[i];
				if(des.isSet && (!des.isIndex || des.next)) return 0;
				if(!fillsOneElem(elem, init->args[i])) return 0;
				if(des.isSet) next = (U64)std::max(des.index, des.rangeEnd);
				count = std::max(count, ++next);
			}
			return count;
		}
	} // namespace detail

	// . name | '[' const-expr [ '...' const-expr ] ']'
	B32 Parser::parseDesignator(Designator& cur) {
		if(accept(TokKind::Dot)) {
			if(!check(TokKind::Identifier)) return fail(peek(), "expected a field name after '.'");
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
			if(!hi || !evalIntConst(hi, hv) || hv < v) return fail(peek(), "invalid range designator");
			cur.rangeEnd = hv;
		}
		return expect(TokKind::RBracket);
	}

	// designator... =
	B32 Parser::parseDesignation(Designator& des) {
		Designator* cur = &des;
		for(;;) {
			if(!parseDesignator(*cur)) return false;
			if(!check(TokKind::Dot) && !check(TokKind::LBracket)) break;
			Designator* nxt = arena.make<Designator>();
			nxt->isSet = true;
			cur->next = nxt;
			cur = nxt;
		}
		if(!expect(TokKind::Assign, "'=' after designator")) return false;
		des.isSet = true;
		return true;
	}

	// [designation] initializer
	B32 Parser::parseInitElement(Expr* list) {
		Designator des;
		if((check(TokKind::Dot) || check(TokKind::LBracket)) && !parseDesignation(des)) return false;
		Expr* el = parseInitializer();
		if(!el) return false;
		list->args.push_back(el);
		list->designators.push_back(des);
		return true;
	}

	// { [ element [, element]... [,] ] } | assignment
	Expr* Parser::parseInitializer() {
		if(!check(TokKind::LBrace)) return parseAssignment();
		Token lb = advance(); // {
		Expr* e = makeExpr(ExprKind::InitList, lb.offset);
		while(!check(TokKind::RBrace)) {
			if(!parseInitElement(e)) return nullptr;
			if(!accept(TokKind::Comma)) break;
		}
		if(!expect(TokKind::RBrace)) return nullptr;
		return e;
	}

	// an integer constant expression, anything else is a diagnostic
	B32 Parser::evalIntConst(const Expr* e, I64& out) {
		if(ConstEval(lay).evalInt(e, out)) return true;
		return fail(peek(), "expected an integer constant expression");
	}
} // namespace rat::cc
