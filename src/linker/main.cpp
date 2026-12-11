#include "linker.h"

#include "cli.h"
#include "string.h"

#include <iostream>

using namespace rat;

namespace detail {
	static const C8* kTool = "ratl";

	void usage(std::ostream& os) {
		os << "usage: ratl [options] <input.o>...\n"
					"\n"
					"  -o <file>            output executable (default a.out)\n"
					"  -L<dir>              add a library search directory\n"
					"  -l<name>             link against lib<name>.so (default: c, m)\n"
					"  -e <sym>             program entry symbol passed to libc (default main)\n"
					"  -dynamic-linker <p>  interpreter to request (default /lib64 loader)\n"
					"  -rpath <dir>         add a DT_RUNPATH dir the loader searches at runtime\n"
					"  @<file>              read additional options from a response file\n"
					"  -h, -help            show this help\n"
					"  -version             show version\n"
					"\n"
					"rat:\n"
					"  -target <os>         linux (default) or windows (WIP)\n"
					"\n"
					"other options are ignored for compiler-driver compatibility\n";
	}

	// expand @response files and split -Wl,a,b
	List<String> expandArgs(I32 argc, C8** argv) {
		List<String> out;
		for(I32 i = 1; i < argc; ++i) {
			String a = argv[i], text;
			if(a.rfind("-Wl,", 0) == 0)
				text = a.substr(4);
			B32 expand = !text.empty();
			if(!expand && a.rfind('@', 0) == 0) {
				std::ifstream f(a.substr(1));
				expand = f && readAll(f, text);
			}
			if(!expand)
				out.push_back(std::move(a));
			else
				for(String& t : splitTokens(text))
					out.push_back(std::move(t));
		}
		return out;
	}

	I32 run(I32 argc, C8** argv) {
		LinkOptions opt;
		opt.output = "a.out";

		List<String> args = expandArgs(argc, argv);
		for(U64 i = 0; i < args.size(); ++i) {
			String arg = args[i];
			cli::stdFlags(kTool, arg, usage);
			if(arg == "-o")
				opt.output = nextArg(kTool, args, i, "-o");
			else if(arg == "-target") {
				String t = nextArg(kTool, args, i, "-target");
				if(t != "linux" && t != "windows")
					return cli::error(kTool, "unknown -target '" + t + "'");
				opt.target = t == "linux" ? LinkTarget::LinuxX64 : LinkTarget::WindowsX64;
			} else if(parseLinkOption(kTool, args, i, opt))
				;
			else if(arg.size() > 1 && arg[0] == '-')
				continue; // ignore unknown driver flags
			else
				opt.inputs.push_back(arg);
		}

		if(opt.inputs.empty())
			return cli::error(kTool, "no input files");

		String err;
		if(link(opt, err))
			return 0;
		std::cerr << kTool << ": " << err << "\n";
		return 1;
	}
} // namespace detail

I32 main(I32 argc, C8** argv) {
	return cli::guardedMain(::detail::kTool, ::detail::run, argc, argv);
}
