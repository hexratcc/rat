#include "parse/parser.h"

namespace rat::cc {
	// string-literal...
	// adjacent literals concatenate
	B32 Parser::parseStrings(String& out, const C8* where) {
		if(!check(TokKind::StringLiteral))
			return fail(peek(), String("expected a string literal in ") + where);
		while(check(TokKind::StringLiteral))
			if(!parseStringLiteral(advance(), 1, out)) return false;
		return true;
	}

	// asm [ volatile | inline ]... ( "" [: [ string-literal [, string-literal]... ]]... ) ;
	// only the empty template, a compiler barrier. Clobber strings are skipped, it clobbers all memory
	Stmt* Parser::parseAsmStatement() {
		Token kw = advance(); // asm
		while(check(TokKind::KwVolatile) || check(TokKind::KwInline)) advance();
		String text;
		if(!expect(TokKind::LParen, "'(' after 'asm'") || !parseStrings(text, "'asm'")) return nullptr;
		if(!text.empty()) return fail(kw, "inline assembly with a non-empty template is not supported");
		while(accept(TokKind::Colon))
			while(check(TokKind::StringLiteral) || check(TokKind::Comma)) advance();
		if(!accept(TokKind::RParen)) return fail(peek(), "asm operands are not supported");
		if(!expect(TokKind::Semicolon, "';' after an 'asm' statement")) return nullptr;
		return makeStmt(StmtKind::Asm, kw.offset);
	}

	// [ alias ( string-literal... ) | asm | noinline | gnu_inline | alignas ]...
	// the markers the preprocessor leaves behind, in any order. An asm label is rejected
	B32 Parser::parseDeclAttributes(const String*& aliasOut, B32& noInlineOut, U32& alignOut) {
		for(;;) {
			if(accept(TokKind::KwAlias)) {
				String target;
				if(!expect(TokKind::LParen, "'(' after an alias attribute") ||
					 !parseStrings(target, "an alias attribute") || !expect(TokKind::RParen))
					return false;
				aliasOut = arena.make<String>(std::move(target));
			} else if(check(TokKind::KwAsm)) {
				return fail(peek(), "asm labels on declarations are not supported");
			} else if(accept(TokKind::KwNoinline)) {
				noInlineOut = true;
			} else if(accept(TokKind::KwGnuInline)) {
				// counts only in the specifiers
			} else if(check(TokKind::KwAlignas)) {
				if(!parseAlignasSpec(alignOut)) return false;
			} else {
				return true;
			}
		}
	}
} // namespace rat::cc
