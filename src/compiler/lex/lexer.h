#pragma once

#include "core.h"

namespace rat::cc {
	enum class TokKind : U8 {
#define TOK(kind, ...) kind,
#include "lex/tokens.inc"
#undef TOK
	};

	struct Token {
		TokKind kind = TokKind::Eof;
		U32 offset = 0; // index of the token in its stream
		U32 line = 1;		// 1-based line of the first character
		U16 col = 1;		// 1-based column of the first character, saturating
		U16 file = 0;		// index into TokenStream::files
	};
	static_assert(sizeof(Token) == 16, "Token is copied by value in the parser");

	namespace detail {
		B32 validIntSuffix(const C8* s, U32 n);
		B32 validFloatSuffix(const C8* s, U32 n);

		TokKind numberKind(const String& s);
		// one past the closing quote of the literal opening at s[i], 0 when unterminated
		U64 quotedEnd(const C8* s, U64 n, U64 i);
		B32 ucnAt(const String& s, U32 i, U32 end);
		// decode one escape after its backslash, returns the error or nullptr
		const C8* decodeEscape(const String& s, U32& i, U32 end, U32 maxVal, U32& out);
		const C8* decodeUcn(const String& s, U32& i, U32 end, U32& cp);
		// bytes per char16_t or char32_t unit of a literal, 0 when it has neither
		U32 unsignedUnitBytes(const String& literal);
	} // namespace detail

	const C8* tokKindName(TokKind kind);
} // namespace rat::cc
