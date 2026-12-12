#include "builtin_headers.h"
#include "driver.h"
#include "predef.h"

#include "emit/emit.h"
#include "lex/token_stream.h"
#include "parse/parser.h"
#include <chrono>
#include <cstdlib>
#include <iostream>
#ifdef __GLIBC__
#include <malloc.h>
#endif

#include "cli.h"
#include "rat.h"
#include "string.h"

using namespace rat;
using namespace rat::cc;

namespace detail {
	using PhaseClock = std::chrono::steady_clock;

	struct Options {
		List<String> inputs;
		String output;
		B32 compileOnly = false;
		B32 runProgram = false;
		List<String> programArgs;
		DepFileOptions deps;
		LinkOptions link;
		U32 optLevel = 0;
		String passSpec;					// -fpasses=: exact opt pipeline
		String machineSpec;				// -fmachine-passes=: exact x86 machine pipeline
		List<String> extraPasses; // individual -f<pass> requests (in order)
		B32 timePasses = false;
		B32 passStats = false;
		B32 preprocessOnly = false;
		B32 noStdInc = false;	 // -nostdinc: skip builtin headers
		B32 noPredefs = false; // -undef: skip predefs
		U32 debugLevel = 0;
		String targetSpec; // -target
		PpOptions pp;
	};

	static const C8* kTool = "ratcc";

	F64 msSince(PhaseClock::time_point t0) {
		return std::chrono::duration<F64, std::milli>(PhaseClock::now() - t0).count();
	}
	// frontend phase times, printed with -ftime-passes
	static F64 gReadMs = 0, gPpMs = 0;

	TargetTriple defaultTriple() {
		TargetTriple t;
#if defined(_WIN32)
		t.os = OS::Windows; // native builds default to the host platform
#endif
		return t;
	}

	// the default target, -target overrides it
	TargetTriple& targetTriple() {
		static TargetTriple triple = defaultTriple();
		return triple;
	}

	// opt passes, then the x86 machine pipeline, -fmachine-passes replaces the default one
	void addPasses(PassManager& pm, const Options& opt, std::ostream& out) {
		B32 optimize = opt.optLevel >= 1;
		B32 useDefault = opt.passSpec.empty() && optimize;
		List<String> names = useDefault ? defaultOptPipeline() : splitTokens(opt.passSpec);
		names.insert(names.end(), opt.extraPasses.begin(), opt.extraPasses.end());
		for(const String& name : names)
			if(!pm.add(createPass(name, std::cerr)))
				cli::die(kTool, "unknown pass '" + name + "' (see -list-passes)");
		List<String> machineNames = splitTokens(opt.machineSpec);
		for(const String& name : machineNames)
			if(!pm.add(createMachinePass(name, out)))
				cli::die(kTool, "unknown machine pass '" + name + "' (see -list-passes)");
		if(!machineNames.empty())
			return;
		pm.add(createMachinePass("x86-lower", out));
		MachinePass* regalloc = pm.add(createMachinePass("regalloc", out));
		static_cast<RegAllocPass*>(regalloc)->setLocal(!optimize);
		if(optimize) {
			pm.add(createMachinePass("x86-peephole", out));
			pm.add(createMachinePass("x86-layout", out));
		}
		pm.add(createMachinePass("x86-encode", out));
	}

	void usage(std::ostream& os) {
		os << "usage: ratcc [options] <input>...\n"
					"\n"
					"  .c and - (stdin) are compiled, .o .a .so and other inputs are linked\n"
					"  -o <file>             output path (default a.out, with -c <input>.o)\n"
					"  -c                    compile only, do not link\n"
					"  -E                    preprocess only, to stdout or -o\n"
					"  -I<dir> -D<m> -U<m>   preprocessor include dir, define, undefine\n"
					"  -O0 / -O1             optimization level (default -O0), -O2 -O3 -Os mean -O1\n"
					"                        -O0 puts locals in memory, -f passes below -g2 keep SSA\n"
					"  -g[0..3]              debug info (DWARF),\n"
					"                        also -ggdb[0..3], -gline-tables-only, -gdwarf[-5]\n"
					"  -nostdinc             do not provide the builtin C standard headers\n"
					"  -undef                do not predefine the builtin target macros\n"
					"  -l<lib> -L<dir>       link against lib<lib>, add a library search dir\n"
					"  -Wl,<a,b,...>         pass options to the linker (see ratl -help)\n"
					"  -MD -MMD -MF <f> -MT <t> -MP\n"
					"                        write make deps, -MMD skips builtin headers\n"
					"  -target <triple>      x86_64-linux (default) or x86_64-windows\n"
					"  -h, -help             show this help\n"
					"  -version              show version\n"
					"\n"
					"rat extensions:\n"
					"  -f<pass>              append one opt pass (see -list-passes)\n"
					"  -fpasses=<a,b,...>    exact opt pipeline, overrides the -O selection\n"
					"  -fmachine-passes=<a,b,...>\n"
					"                        exact machine pipeline for the x86 backend\n"
					"  -ftime-passes         print per-phase and per-pass timing to stderr\n"
					"  -fpass-stats          print pass statistics to stderr\n"
					"  -list-passes          list available passes and exit\n"
					"  -run <input.c> <args> compile, link and run in memory, args go to the program\n"
					"\n"
					"-W*, -std=, -pthread, -pipe and a few -f/-m flags are ignored.\n"
					"-fPIC -fpic -fPIE -shared -S -static -m32 -fshort-enums are rejected.\n";
	}

	// -X<v> and -X <v>
	String joinedValue(const List<String>& args, U64& i, U64 nameSize) {
		if(args[i].size() > nameSize)
			return args[i].substr(nameSize);
		return nextArg(kTool, args, i, args[i].c_str());
	}

	// the gcc and clang spellings, the last one wins
	U32 parseDebugLevel(const String& arg) {
		if(arg == "-g" || arg == "-ggdb" || arg == "-gdwarf" || arg == "-gdwarf-5")
			return 2;
		if(arg == "-gline-tables-only")
			return 1;
		U32 digit = arg.rfind("-ggdb", 0) == 0 ? 5 : 2;
		if(arg.size() != digit + 1 || arg[digit] < '0' || arg[digit] > '3')
			cli::die(kTool, "unknown option '" + arg + "'");
		return (U32)(arg[digit] - '0');
	}

	// clang-format off
	static const Set<String> kUnsupportedFlags = {
			"-fPIC", "-fpic", "-fPIE", "-shared", "-S", "-static", "-m32", "-fshort-enums"};
	static const Set<String> kIgnoredFlags = {
			"-std=c89", "-std=c99", "-std=c11", "-std=gnu99", "-std=gnu11", "-pthread", "-march=x86-64",
			"-pipe", "-fno-common", "-fno-strict-aliasing", "-fno-math-errno"};
	// clang-format on

	// libtool splits -rpath and its dir over two -Wl,
	void addLinkerArgs(const String& linkerText, Options& opt) {
		List<String> args = splitTokens(linkerText);
		for(U64 k = 0; k < args.size(); ++k)
			if(!parseLinkOption(kTool, args, k, opt.link) && args[k][0] != '-')
				opt.inputs.push_back(args[k]);
	}

	B32 parseOption(const List<String>& args, U64& i, Options& opt, String& linkerText) {
		const String& arg = args[i];
		if(arg == "-list-passes") {
			listPasses(std::cout, true);
			std::exit(0);
		} else if(kUnsupportedFlags.count(arg))
			cli::die(kTool, "unsupported option '" + arg + "'");
		else if(arg.rfind("-Wl,", 0) == 0)
			linkerText += "," + arg.substr(4);
		else if(kIgnoredFlags.count(arg) || arg.rfind("-W", 0) == 0 || arg.rfind("-mtune=", 0) == 0)
			;
		else if(arg == "-O0")
			opt.optLevel = 0;
		else if(arg == "-O" || arg == "-O1" || arg == "-O2" || arg == "-O3" || arg == "-Os")
			opt.optLevel = 1;
		else if(arg == "-c")
			opt.compileOnly = true;
		else if(arg == "-E")
			opt.preprocessOnly = true;
		else if(arg == "-run")
			opt.runProgram = true;
		else if(arg == "-nostdinc")
			opt.noStdInc = true;
		else if(arg == "-undef")
			opt.noPredefs = true;
		else if(arg == "-ftime-passes")
			opt.timePasses = true;
		else if(arg == "-fpass-stats")
			opt.passStats = true;
		else if(arg == "-MD" || arg == "-MMD") {
			opt.deps.enabled = true;
			opt.deps.skipBuiltinHeaders = arg == "-MMD";
		} else if(arg == "-MP")
			opt.deps.phonyHeaders = true;
		else if(arg == "-target")
			opt.targetSpec = nextArg(kTool, args, i, "-target");
		else if(arg.rfind("-target=", 0) == 0)
			opt.targetSpec = arg.substr(8);
		else if(arg == "-fpasses")
			opt.passSpec = nextArg(kTool, args, i, "-fpasses");
		else if(arg.rfind("-fpasses=", 0) == 0)
			opt.passSpec = arg.substr(9);
		else if(arg == "-fmachine-passes")
			opt.machineSpec = nextArg(kTool, args, i, "-fmachine-passes");
		else if(arg.rfind("-fmachine-passes=", 0) == 0)
			opt.machineSpec = arg.substr(17);
		else if(arg.rfind("-o", 0) == 0)
			opt.output = joinedValue(args, i, 2);
		else if(arg.rfind("-I", 0) == 0)
			opt.pp.includeDirs.push_back(joinedValue(args, i, 2));
		else if(arg.rfind("-D", 0) == 0)
			opt.pp.defines.push_back(joinedValue(args, i, 2));
		else if(arg.rfind("-U", 0) == 0)
			opt.pp.undefs.push_back(joinedValue(args, i, 2));
		else if(arg.rfind("-l", 0) == 0)
			opt.link.libs.push_back(joinedValue(args, i, 2));
		else if(arg.rfind("-L", 0) == 0)
			opt.link.libPaths.push_back(joinedValue(args, i, 2));
		else if(arg.rfind("-MF", 0) == 0)
			opt.deps.path = joinedValue(args, i, 3);
		else if(arg.rfind("-MT", 0) == 0)
			opt.deps.target += (opt.deps.target.empty() ? "" : " ") + joinedValue(args, i, 3);
		else if(arg.rfind("-g", 0) == 0)
			opt.debugLevel = parseDebugLevel(arg);
		else if(arg.rfind("-f", 0) == 0 && createPass(arg.substr(2), std::cerr))
			opt.extraPasses.push_back(arg.substr(2));
		else
			return false;
		return true;
	}

	Options parseArgs(I32 argc, C8** argv) {
		Options opt;
		String linkerText;
		List<String> args(argv + 1, argv + argc);
		for(U64 i = 0; i < args.size(); ++i) {
			const String& arg = args[i];
			cli::stdFlags(kTool, arg, usage);
			if(parseOption(args, i, opt, linkerText))
				continue;
			if(arg.size() > 1 && arg[0] == '-')
				cli::die(kTool, "unknown option '" + arg + "'");
			opt.inputs.push_back(arg);
			if(opt.runProgram) {
				opt.programArgs.assign(args.begin() + i, args.end());
				break;
			}
		}
		addLinkerArgs(linkerText, opt);
		return opt;
	}

	TransUnit* parse(TokenStream& ts, Arena& arena) {
		Parser parser(ts, arena, TargetLayout::forTriple(targetTriple()));
		TransUnit* unit = parser.parseUnit();
		if(!unit)
			std::cerr << parser.error() << "\n";
		return unit;
	}

	I32 emitViaModule(const Options& opt, TokenStream& ts, std::ostream& os) {
		X86Target target(targetTriple());

		Arena& arena = *new Arena;
		PhaseClock::time_point t0 = PhaseClock::now();
		TransUnit* unit = parse(ts, arena);
		F64 parseMs = msSince(t0);
		if(!unit)
			return 1;

		Module& mod = *new Module;
		B32 noOptPasses = opt.passSpec.empty() && opt.extraPasses.empty();
		B32 localsInMemory = opt.optLevel == 0 && (opt.debugLevel > 1 || noOptPasses);
		Emitter emitter(mod, TargetLayout::forTriple(targetTriple()), localsInMemory);
		if(opt.debugLevel)
			emitter.enableDebug(ts, opt.debugLevel > 1);
		t0 = PhaseClock::now();
		B32 emitOk = emitter.emit(*unit);
		F64 emitMs = msSince(t0);
		for(const String& w : emitter.warnings())
			std::cerr << ts.file() << ": " << w << "\n";
		if(!emitOk) {
			std::cerr << ts.file() << ": " << emitter.error() << "\n";
			return 1;
		}
		if(opt.timePasses) {
			std::cerr << "frontend: read " << gReadMs << "ms, preprocess+tokens " << gPpMs << "ms, ";
			std::cerr << "parse " << parseMs << "ms, ast-to-ir " << emitMs << "ms\n";
		}

		PassManager& pm = *new PassManager(target);
		addPasses(pm, opt, os);
		pm.run(mod);
		if(opt.passStats)
			pm.printStats(mod, std::cerr);
		if(opt.timePasses)
			pm.printTimingReport(std::cerr);
		return 0;
	}

	B32 preprocess(const Options& opt, const String& input, TokenStream& ts, String* text) {
		String source;
		String readPath = input == "-" ? "" : input;
		PhaseClock::time_point tRead = PhaseClock::now();
		if(!cli::readInput(kTool, readPath, source))
			return false;
		String path = readPath.empty() ? "<stdin>" : input;
		gReadMs = msSince(tRead);
		if(!opt.noPredefs)
			source = builtinPredefs(targetTriple()) + "#line 1 \"" + path + "\"\n" + source;

		String ppErr;
		PhaseClock::time_point tPp = PhaseClock::now();
		B32 ppOk = preprocessToTokens(path, source, opt.pp, ts, text, ppErr);
		gPpMs = msSince(tPp);
		if(!ppOk)
			cli::error(kTool, ppErr);
		return ppOk;
	}

	I32 preprocessOnly(const Options& opt) {
		if(opt.inputs.size() > 1)
			return cli::error(kTool, "-E takes one input");
		String pped;
		TokenStream ts;
		if(!preprocess(opt, opt.inputs.empty() ? "-" : opt.inputs[0], ts, &pped))
			return 1;
		std::ofstream file;
		if(!opt.output.empty() && !cli::openOutput(kTool, opt.output, file))
			return 1;
		std::ostream& out = opt.output.empty() ? std::cout : file;
		out << pped;
		return 0;
	}

	I32 compileFile(const Options& opt, const String& input, const String& object) {
		TokenStream& ts = *new TokenStream; // never freed, as the compile state
		if(!preprocess(opt, input, ts, nullptr))
			return 1;
		std::ofstream file;
		if(!cli::openOutput(kTool, object, file, true))
			return 1;
		I32 status = emitViaModule(opt, ts, file);
		file.close();
		if(status) {
			removeFailedOutput(object);
			return status;
		}
		String err;
		String depObject = opt.compileOnly ? object : objectNameOf(input);
		if(opt.deps.enabled && !writeDepFile(opt.deps, depObject, input, ts.includes, err))
			return cli::error(kTool, err);
		return 0;
	}

	I32 compileAndLink(Options& opt) {
		I64 sourceCount = std::count_if(opt.inputs.begin(), opt.inputs.end(), isSourceInput);
		if(opt.compileOnly && !opt.output.empty() && sourceCount > 1)
			return cli::error(kTool, "cannot specify -o with -c and multiple files");
		String err;
		for(const String& input : opt.inputs) {
			if(!isSourceInput(input)) {
				opt.link.inputs.push_back(input);
				continue;
			}
			String object = opt.compileOnly && !opt.output.empty() ? opt.output : objectNameOf(input);
			if(!opt.compileOnly && !makeTempObject(object, err))
				return cli::error(kTool, err);
			if(I32 status = compileFile(opt, input, object))
				return status;
			opt.link.inputs.push_back(object);
		}
		if(opt.compileOnly)
			return 0;
		if(opt.runProgram) {
			if(opt.programArgs.empty())
				opt.programArgs.push_back(opt.inputs.back());
			linkAndRun(opt.link, opt.programArgs, err);
		} else {
			opt.link.output = opt.output.empty() ? "a.out" : opt.output;
			if(rat::link(opt.link, err))
				return 0;
		}
		return cli::error(kTool, err);
	}

	I32 run(I32 argc, C8** argv) {
		Options opt = parseArgs(argc, argv);

		if(!opt.targetSpec.empty()) {
			TargetTriple triple;
			String err;
			if(!TargetTriple::parse(opt.targetSpec, triple, err))
				return cli::error(kTool, err);
			targetTriple() = triple;
		}
		if(!opt.noStdInc)
			opt.pp.includeDirs.push_back(builtinIncludeDir());
		if(opt.preprocessOnly)
			return preprocessOnly(opt);
		if(opt.inputs.empty())
			return cli::error(kTool, "no input files");
		return compileAndLink(opt);
	}
} // namespace detail

I32 main(I32 argc, C8** argv) {
#ifdef __GLIBC__
	// batch process: never return memory mid-run, keep big blocks off mmap
	mallopt(M_TRIM_THRESHOLD, 1 << 29);
	mallopt(M_MMAP_THRESHOLD, 1 << 29);
	mallopt(M_TOP_PAD, 1 << 26);
#endif
	return cli::guardedMain(::detail::kTool, ::detail::run, argc, argv);
}
