#pragma once

#include "lex/lexer.h"
#include "parse/ast.h"

namespace rat::cc::detail {
	// what one token kind means to the parser, see tokens.inc
	struct TokSyntax {
		enum Spec : U8 {
			None = 0,
			Qualifier = 1, // parsePointers takes these too
			Storage = 2,	 // counts toward the one storage class allowed
			FuncSpec = 4,
			TypeWord = 8,
			TypeHead = 16, // enum, struct, union, typeof, alignas, mode
		};
		I32 binaryPrec; // 0 when not a binary operator
		ExprOp binaryOp;
		ExprOp unaryOp;
		ExprOp assignOp;
		U8 spec;
	};

	inline constexpr TokSyntax kTokSyntax[] = {
#define TOK(kind, spelling, prec, binary, unary, assign, spec)                                     \
	{prec, ExprOp::binary, ExprOp::unary, ExprOp::assign, TokSyntax::spec},
#include "lex/tokens.inc"
#undef TOK
	};

	inline const TokSyntax& tokSyntax(TokKind kind) { return kTokSyntax[(U32)kind]; }
	B32 isTypeQualifier(TokKind kind);
	B32 isQualOrStorage(TokKind kind);
	void addQualifier(CType& t, TokKind qual);
	void addTopQualifiers(CType& t, const CType& quals);

	void utf8Encode(String& out, U32 cp);
	U32 utf8Decode(const String& bytes, U32& i, U32 n);
	void appendCodeUnits(String& out, U32 cp, U32 unitBytes);
	U32 escapeMaxVal(C8 prefix);
	B32 isAbsName(const String& name);
	Pair<U32, U32> quotedRange(const String& s, C8 quote);
	B32 fillsOneElem(CType elem, const Expr* item);
	U64 initArrayCount(CType elem, const Expr* init);
} // namespace rat::cc::detail
