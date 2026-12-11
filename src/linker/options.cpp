#include "linker.h"

#include "cli.h"

namespace rat {
	namespace detail {
		// gnu-ld flags we ignore together with their separate argument
		// clang-format off
		static const Set<String> kSkipArg = {
				"--version-script", "-soname", "--soname", "--hash-style", "-m", "-z", "-T", "-R",
				"--defsym", "--exclude-libs", "-plugin", "--sysroot", "-a"};
		// clang-format on
	} // namespace detail

	String nextArg(const C8* tool, const List<String>& args, U64& i, const C8* what) {
		if(++i >= args.size())
			cli::die(tool, String(what) + " expects an argument");
		return args[i];
	}

	B32 parseLinkOption(const C8* tool, const List<String>& args, U64& i, LinkOptions& opt) {
		const String& arg = args[i];
		if(arg == "-e" || arg == "--entry")
			opt.entry = nextArg(tool, args, i, "-e");
		else if(arg.rfind("--dynamic-linker=", 0) == 0)
			opt.interp = arg.substr(17);
		else if(arg == "-dynamic-linker" || arg == "--dynamic-linker")
			opt.interp = nextArg(tool, args, i, "-dynamic-linker");
		else if(arg.rfind("-rpath=", 0) == 0)
			opt.rpaths.push_back(arg.substr(7));
		else if(arg == "-rpath" || arg == "--rpath")
			opt.rpaths.push_back(nextArg(tool, args, i, "-rpath"));
		else if(arg == "-L" || arg == "--library-path")
			opt.libPaths.push_back(nextArg(tool, args, i, "-L"));
		else if(arg.rfind("-L", 0) == 0)
			opt.libPaths.push_back(arg.substr(2));
		else if(arg == "-l" || arg == "--library")
			opt.libs.push_back(nextArg(tool, args, i, "-l"));
		else if(arg.rfind("-l", 0) == 0)
			opt.libs.push_back(arg.substr(2));
		else if(detail::kSkipArg.count(arg))
			nextArg(tool, args, i, arg.c_str()); // ignore flag + arg
		else
			return false;
		return true;
	}
} // namespace rat
