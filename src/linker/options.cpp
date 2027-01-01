#include "linker.h"

#include "cli.h"

namespace rat {
	namespace detail {
		// gnu-ld flags we ignore together with their separate argument
		constexpr const C8* kSkipArg[] = {
				"--version-script",
				"-soname",
				"--soname",
				"--hash-style",
				"-m",
				"-z",
				"-T",
				"-R",
				"--defsym",
				"--exclude-libs",
				"-plugin",
				"--sysroot",
				"-a",
		};

		B32 skipsArg(const String& flag) {
			for(const C8* known : kSkipArg)
				if(flag == known) return true;
			return false;
		}
	} // namespace detail

	B32 parseLinkOption(const C8* tool, const List<String>& args, U64& i, LinkOptions& opt) {
		const String& arg = args[i];
		if(cli::value(tool, args, i, "-dynamic-linker", opt.interp)) return true;
		if(cli::value(tool, args, i, "--dynamic-linker", opt.interp)) return true;
		String dir;
		B32 isRpath = cli::value(tool, args, i, "-rpath", dir);
		if(!isRpath) isRpath = cli::value(tool, args, i, "--rpath", dir);
		if(isRpath) {
			opt.rpaths.push_back(dir);
			return true;
		}
		if(arg == "-e" || arg == "--entry")
			opt.entry = cli::nextArg(tool, args, i);
		else if(arg == "-L" || arg == "--library-path")
			opt.libPaths.push_back(cli::nextArg(tool, args, i));
		else if(arg.rfind("-L", 0) == 0)
			opt.libPaths.push_back(arg.substr(2));
		else if(arg == "-l" || arg == "--library")
			opt.libs.push_back(cli::nextArg(tool, args, i));
		else if(arg.rfind("-l", 0) == 0)
			opt.libs.push_back(arg.substr(2));
		else if(detail::skipsArg(arg))
			cli::nextArg(tool, args, i);
		else
			return false;
		return true;
	}
} // namespace rat
