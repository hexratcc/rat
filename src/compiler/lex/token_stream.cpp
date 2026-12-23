#include "lex/token_stream.h"

#include "lex/preprocess_detail.h"

namespace rat::cc {
	// the tokens.inc spellings double as the keyword/punct table
	static_assert((U32)TokKind::KwAlignas + 1 == (U32)TokKind::LParen,
								"keywords and punctuators must be contiguous");

	namespace detail {
		// clang-format off
		const Pair<const C8*, TokKind> kAltSpellings[] = {
				{"__typeof", TokKind::KwTypeof}, {"__typeof__", TokKind::KwTypeof},
				{"__int128_t", TokKind::KwInt128}, {"__uint128_t", TokKind::KwInt128},
				// not macros, so #define inline __inline__ works
				{"__inline", TokKind::KwInline}, {"__inline__", TokKind::KwInline},
				{"<:", TokKind::LBracket}, {":>", TokKind::RBracket},
				{"<%", TokKind::LBrace}, {"%>", TokKind::RBrace},
		};
		// clang-format on

		void pushToken(TokenStream& ts, Token tok, const String* text) {
			tok.offset = (U32)ts.toks.size();
			ts.toks.push_back(tok);
			ts.texts.push_back(text);
		}

		U16 fileIndex(TokenStream& ts, const String* file, Map<const String*, U16>& indexOfFile) {
			// shortcut: files past the 65536th share its index
			auto [it, added] = indexOfFile.try_emplace(file, (U16)std::min<U64>(ts.files.size(), 0xFFFF));
			if(added) ts.files.push_back(*file);
			return it->second;
		}

		TokKind tokKindOf(const PpToken& t, const Map<const String*, TokKind>& kw) {
			if(t.kind == Pk::Num) return numberKind(*t.text);
			if(t.kind == Pk::Char) return TokKind::CharConstant;
			if(t.kind == Pk::Str) return TokKind::StringLiteral;
			auto it = kw.find(t.text);
			if(it != kw.end()) return it->second;
			return t.kind == Pk::Id ? TokKind::Identifier : TokKind::Error;
		}
	} // namespace detail

	B32 preprocessToTokens(const String& path,
												 const String& source,
												 const PpOptions& opts,
												 TokenStream& ts,
												 String* text,
												 String& err) {
		detail::Preprocessor pp(opts);
		if(!pp.run(path, source, err)) return false;
		if(text) *text = pp.serialize();

		// pointer-keyed keyword/punct maps over the pp interner
		Map<const String*, TokKind> kindOf;
		kindOf.reserve(256);
		for(U32 k = (U32)TokKind::KwAuto; k <= (U32)TokKind::ShrEq; ++k)
			kindOf[pp.interner.intern(tokKindName((TokKind)k))] = (TokKind)k;
		for(const auto& [spelling, kind] : detail::kAltSpellings)
			kindOf[pp.interner.intern(spelling)] = kind;

		ts.fileName = path;
		ts.includes = std::move(pp.includes);
		ts.toks.reserve(pp.out.size() + 1);
		ts.texts.reserve(pp.out.size() + 1);
		Map<const String*, U16> indexOfFile;
		const String* lastFile = nullptr;
		U16 file = 0;
		for(const detail::PpToken& t : pp.out) {
			if(t.file != lastFile) {
				file = detail::fileIndex(ts, t.file, indexOfFile);
				lastFile = t.file;
			}
			detail::pushToken(ts, {detail::tokKindOf(t, kindOf), 0, t.line, t.col, file}, t.text);
		}
		if(ts.files.empty()) ts.files.push_back(path);
		U32 eofLine = ts.toks.empty() ? 1 : ts.toks.back().line;
		const String* emptyText = pp.interner.intern(std::string_view());
		detail::pushToken(ts, {TokKind::Eof, 0, eofLine, 1, file}, emptyText);

		// tokens reference interned spellings, take ownership of the pool
		ts.ownedText = std::move(pp.interner.store);
		return true;
	}
} // namespace rat::cc
