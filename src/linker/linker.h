#pragma once

#include "core.h"

namespace rat {
	struct LinkOptions {
		List<String> inputs;
		String output = "a.out";
		List<String> libPaths; // -L dirs
		List<String> libs;		 // -l names
		String interp;
		List<String> rpaths; // DT_RUNPATH dirs
		String entry = "main";
	};

	namespace detail {
		B32 skipsArg(const String& flag);
	} // namespace detail

	B32 link(const LinkOptions& opt, String& err);

	B32 parseLinkOption(const C8* tool, const List<String>& args, U64& i, LinkOptions& opt);
} // namespace rat
