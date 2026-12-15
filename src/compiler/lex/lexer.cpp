#include "lex/lexer.h"

#include "lex/char_class.h"

namespace rat::cc {
	namespace detail {
		// clang-format off
		const C8* const kTokNames[] = {
				// literals and specials
				"eof", "error", "identifier", "int-constant", "float-constant", "char-constant",
				"string-literal",
				// keywords
				"auto", "break", "case", "char", "const", "continue", "default", "do", "double",
				"else", "enum", "extern", "float", "for", "goto", "if", "inline", "int", "long",
				"register", "restrict", "return", "short", "signed", "sizeof", "static", "struct",
				"switch", "typedef", "union", "unsigned", "void", "volatile", "while", "_Bool",
				"_Complex", "_Imaginary", "_Generic", "_Static_assert", "_Noreturn", "_Thread_local",
				"__real__", "__imag__", "typeof", "__rat_noinline__", "__rat_alias__", "asm", "_Alignof",
				"_Alignas",
				// punctuation
				"(", ")", "{", "}", "[", "]", ";", ",", ".", "->", "...", "+", "-", "*", "/", "%",
				"++", "--", "&", "|", "^", "~", "!", "&&", "||", "<", ">", "<=", ">=", "==", "!=",
				"<<", ">>", "?", ":", "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=",
				">>=",
		};
		// clang-format on
		static_assert(sizeof(kTokNames) / sizeof(kTokNames[0]) == (U32)TokKind::ShrEq + 1,
									"kTokNames must cover every TokKind");

		B32 validIntSuffix(const C8* s, U32 n) {
			B32 haveU = false;
			B32 haveL = false;
			U32 i = 0;
			while(i < n) {
				C8 c = s[i];
				if((c == 'u' || c == 'U') && !haveU) {
					haveU = true;
					++i;
				} else if((c == 'l' || c == 'L') && !haveL) {
					haveL = true;
					// a long-long suffix must repeat the same letter
					i += (i + 1 < n && s[i + 1] == c) ? 2 : 1;
				} else {
					return false;
				}
			}
			return true;
		}

		B32 validFloatSuffix(const C8* s, U32 n) {
			B32 haveSize = false;
			B32 imag = false;
			for(U32 i = 0; i < n; ++i) {
				C8 c = s[i];
				if(c == 'f' || c == 'F' || c == 'l' || c == 'L') {
					if(haveSize)
						return false;
					haveSize = true;
				} else if(c == 'i' || c == 'I' || c == 'j' || c == 'J') {
					if(imag)
						return false;
					imag = true;
				} else
					return false;
			}
			return true;
		}

		// a pp-number is a float when it has a fraction or an exponent
		TokKind numberKind(const String& s) {
			B32 hex = s.size() >= 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X');
			B32 isFloat = s.find_first_of(hex ? ".pP" : ".eE") != String::npos;
			return isFloat ? TokKind::FloatConstant : TokKind::IntConstant;
		}

		U64 quotedEnd(const C8* s, U64 n, U64 i) {
			C8 quote = s[i];
			U64 j = i + 1;
			while(j < n && s[j] != quote) {
				if(s[j] == '\\' && j + 1 < n)
					j += 2;
				else if(s[j] == '\n')
					break;
				else
					++j;
			}
			return j < n && s[j] == quote ? j + 1 : 0;
		}

		B32 ucnAt(const String& s, U32 i, U32 end) { return i < end && (s[i] == 'u' || s[i] == 'U'); }

		// after \ : ucn | simple-escape | ? | x hex-digit... | octal-digit [octal-digit [octal-digit]]
		// any other character stands for itself
		const C8* decodeEscape(const String& s, U32& i, U32 end, U32 maxVal, U32& out) {
			if(ucnAt(s, i, end))
				return decodeUcn(s, i, end, out);
			if(i >= end)
				return "unterminated escape";
			C8 e = s[i++];
			U8 simple = 0;
			if(simpleEscape(e, simple)) {
				out = simple;
				return nullptr;
			}
			if(e == 'x') {
				if(i >= end || !isHexDigit(s[i]))
					return "expected hex digits in escape";
				U32 hv = 0;
				while(i < end && isHexDigit(s[i]))
					hv = hv * 16 + (U32)hexVal(s[i++]);
				if(hv > maxVal)
					return "hex escape out of range";
				out = hv;
				return nullptr;
			}
			if(!isOctalDigit(e)) {
				out = (U8)e;
				return nullptr;
			}
			U32 ov = (U32)(e - '0');
			for(U32 k = 0; k < 2 && i < end && isOctalDigit(s[i]); ++k, ++i)
				ov = ov * 8 + (U32)(s[i] - '0');
			if(ov > maxVal)
				return "octal escape out of range";
			out = ov;
			return nullptr;
		}

		// after \ : u hex-quad | U hex-quad hex-quad
		const C8* decodeUcn(const String& s, U32& i, U32 end, U32& cp) {
			C8 kind = s[i++]; // 'u' or 'U'
			U32 ndigits = (kind == 'u') ? 4 : 8;
			if(i + ndigits > end)
				return "incomplete universal character name";
			U32 v = 0;
			for(U32 k = 0; k < ndigits; ++k) {
				if(!isHexDigit(s[i + k]))
					return "universal character name requires hex digits";
				v = v * 16 + (U32)hexVal(s[i + k]);
			}
			i += ndigits;
			if((v >= 0xD800 && v <= 0xDFFF) || v > 0x10FFFF)
				return "invalid universal character name";
			cp = v;
			return nullptr;
		}
	} // namespace detail

	const C8* tokKindName(TokKind kind) { return detail::kTokNames[(U32)kind]; }
} // namespace rat::cc
