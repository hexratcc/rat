#pragma once

#include <cstdlib>
#include <fstream>
#include <iostream>

#include "core.h"
#include "file.h"
#include "git_hash.h"
#include "string.h"

namespace rat::cli {
	// "<tool>: <msg>", returns 2
	inline I32 error(const C8* tool, const String& msg) {
		std::cerr << tool << ": " << msg << "\n";
		return 2;
	}

	// error + exit(2)
	[[noreturn]] inline void die(const C8* tool, const String& msg) {
		I32 status = error(tool, msg);
		std::exit(status);
	}

	// -h/-help/--help and -version/--version, shared by every tool
	inline void stdFlags(const C8* tool, const String& arg, void (*usage)(std::ostream&)) {
		if(arg == "-h" || arg == "-help" || arg == "--help") {
			usage(std::cout);
			std::exit(0);
		}
		if(arg == "-version" || arg == "--version") {
			std::cout << tool << " 0.1 (" << GIT_HASH << ", built " __DATE__ " " __TIME__ ")\n";
			std::exit(0);
		}
	}

	// -name <v> and -name=<v>, advances i past a consumed argument
	inline B32 value(const C8* tool, I32 argc, C8** argv, I32& i, const C8* name, String& out) {
		String arg = argv[i];
		U64 n = std::strlen(name);
		if(arg.rfind(name, 0) == 0 && arg.size() > n && arg[n] == '=') {
			out = arg.substr(n + 1);
			return true;
		}
		if(arg != name) return false;
		if(++i >= argc) die(tool, arg + " expects an argument");
		out = argv[i];
		return true;
	}

	inline const String& nextArg(const C8* tool, const List<String>& args, U64& i) {
		if(i + 1 >= args.size()) die(tool, args[i] + " expects an argument");
		return args[++i];
	}

	inline B32
	value(const C8* tool, const List<String>& args, U64& i, const String& name, String& out) {
		if(args[i] == name) {
			out = nextArg(tool, args, i);
			return true;
		}
		if(args[i].rfind(name + "=", 0) != 0) return false;
		out = args[i].substr(name.size() + 1);
		return true;
	}

	// "" reads stdin
	inline B32 readInput(const C8* tool, const String& path, String& source) {
		if(path.empty()) {
			if(readAll(STDIN_FILENO, source)) return true;
			error(tool, "cannot read '<stdin>'");
			return false;
		}
		if(readFile(path, source)) return true;
		error(tool, "cannot read '" + path + "'");
		return false;
	}

	inline B32 openOutput(const C8* tool, const String& path, std::ofstream& f) {
		f.open(path);
		if(f) return true;
		error(tool, "cannot write '" + path + "'");
		return false;
	}

	inline I32 guardedMain(const C8* tool, I32 (*run)(I32, C8**), I32 argc, C8** argv) {
		try {
			return run(argc, argv);
		} catch(const std::bad_alloc&) {
			std::cerr << tool << ": out of memory\n";
		} catch(const std::exception& e) {
			std::cerr << tool << ": internal error: " << e.what() << "\n";
		} catch(...) {
			std::cerr << tool << ": internal error\n";
		}
		return 3;
	}
} // namespace rat::cli
