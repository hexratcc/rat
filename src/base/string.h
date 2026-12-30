#pragma once

#include "core.h"

#include <sstream>

namespace rat {
	inline B32 readAll(std::istream& in, String& out) {
		std::ostringstream ss;
		ss << in.rdbuf();
		out = ss.str();
		return (B32)!in.bad();
	}

	constexpr const C8* kSpaces = " \t\n\v\f\r";

	inline String ltrim(const String& s) {
		U64 first = s.find_first_not_of(kSpaces);
		if(first == String::npos) return String();
		return s.substr(first);
	}

	inline String trim(const String& s) {
		U64 first = s.find_first_not_of(kSpaces);
		if(first == String::npos) return String();
		U64 last = s.find_last_not_of(kSpaces);
		return s.substr(first, last - first + 1);
	}

	// comma/whitespace separated tokens
	inline List<String> splitTokens(String s) {
		for(C8& c : s)
			if(c == ',') c = ' ';
		std::istringstream ss(s);
		List<String> out;
		for(String t; ss >> t;) out.push_back(t);
		return out;
	}

	inline String stripAnsi(const String& s) {
		String out;
		U64 i = 0;
		while(i < s.size()) {
			if(s.compare(i, 2, "\033[") != 0) {
				out.push_back(s[i]);
				++i;
				continue;
			}
			U64 end = s.find('m', i);
			if(end == String::npos) break;
			i = end + 1;
		}
		return out;
	}
} // namespace rat
