#include "ir/text_parser.h"

#include "file.h"
#include "string.h"
#include <atomic>
#include <filesystem>
#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>

#include "rat.h"

using namespace rat;

namespace detail {
	enum class Section {
		None,
		Input,
		Expect
	};

	struct RatTestFile {
		List<String> passes;
		String input;
		String expect;
	};

	String emitToString(Module& m) {
		std::ostringstream os;
		Generic64 target;
		PassManager pm(target);
		pm.add(createPass("text-emitter", os));
		pm.run(m);
		return os.str();
	}

	B32 canonicalIR(const String& text, String& out, String& err) {
		Module m;
		std::ostringstream es;
		if(!parseText(text, m, es)) {
			err = es.str();
			return false;
		}
		out = emitToString(m);
		return true;
	}

	B32 parseRatTestFile(const String& text, RatTestFile& tf, String& err) {
		std::istringstream ss(text);
		String line;
		Section section = Section::None;
		while(std::getline(ss, line)) {
			String t = trim(line);
			if(t.rfind("@name", 0) == 0) {
				section = Section::None;
			} else if(t.rfind("@passes", 0) == 0) {
				tf.passes = splitTokens(t.substr(7));
				section = Section::None;
			} else if(t == "@input") {
				section = Section::Input;
			} else if(t == "@expect") {
				section = Section::Expect;
			} else if(!t.empty() && t[0] == '@') {
				err = "unknown directive: " + t;
				return false;
			} else if(section == Section::Input) {
				tf.input += line + "\n";
			} else if(section == Section::Expect) {
				tf.expect += line + "\n";
			}
		}
		if(tf.input.empty()) {
			err = "missing @input section";
			return false;
		}
		if(tf.expect.empty()) {
			err = "missing @expect section";
			return false;
		}
		return true;
	}

	B32 runRatPasses(Module& mod, const List<String>& passes, String& err) {
		Generic64 target;
		PassManager pm(target);
		std::ostringstream sink;
		for(const String& p : passes) {
			if(!pm.add(createPass(p, sink))) {
				err = "unknown pass: " + p;
				return false;
			}
		}
		pm.run(mod);
		String diags = trim(sink.str());
		if(!diags.empty()) {
			err = "pass diagnostics\n    " + diags;
			return false;
		}
		return true;
	}

	B32 matchesExpect(Module& mod, const String& expect, String& err) {
		String actualCanon;
		String expectCanon;
		String cerr;
		if(!canonicalIR(emitToString(mod), actualCanon, cerr)) {
			err = "cannot re-parse actual output\n    " + trim(cerr);
			return false;
		}
		if(!canonicalIR(expect, expectCanon, cerr)) {
			err = "@expect parse error\n    " + trim(cerr);
			return false;
		}
		if(actualCanon == expectCanon) return true;
		err = "--- expected ---\n" + stripAnsi(expectCanon);
		err += "--- actual ---\n" + stripAnsi(actualCanon);
		return false;
	}

	B32 runRatCase(const String& path, String& err) {
		String text;
		RatTestFile tf;
		if(!readFile(path, text)) {
			err = "cannot read file";
			return false;
		}
		if(!parseRatTestFile(text, tf, err)) return false;

		Module mod;
		std::ostringstream perr;
		if(!parseText(tf.input, mod, perr)) {
			err = "input parse error\n    " + trim(perr.str());
			return false;
		}
		return runRatPasses(mod, tf.passes, err) && matchesExpect(mod, tf.expect, err);
	}

	List<String> collectCases() {
		std::error_code missing;
		List<String> cases;
		for(const C8* dir : {"src/backend/test", "test"})
			for(const auto& entry : std::filesystem::directory_iterator(dir, missing))
				if(entry.path().extension() == ".rat") cases.push_back(entry.path().string());
		std::sort(cases.begin(), cases.end());
		return cases;
	}

	struct SuiteRun {
		List<String> cases;
		std::atomic<U32> next{0};
		std::mutex resultMutex;
		List<String> failures;

		void work();
	};

	void SuiteRun::work() {
		while(true) {
			U32 i = next++; // each thread takes the next open case
			if(i >= cases.size()) return;
			String err;
			B32 ok = false;
			try {
				ok = runRatCase(cases[i], err);
			} catch(const std::exception& e) {
				err = String("unhandled exception: ") + e.what();
			}
			std::lock_guard<std::mutex> lock(resultMutex);
			if(ok) {
				std::cout << "PASS  " << cases[i] << "\n";
			} else {
				std::cout << "FAIL  " << cases[i] << ": " << err << "\n";
				failures.push_back(cases[i]);
			}
		}
	}

	void printSummary(SuiteRun& run) {
		std::sort(run.failures.begin(), run.failures.end());
		if(!run.failures.empty()) std::cout << "\n=== failures ===\n";
		for(const String& path : run.failures) std::cout << "FAIL  " << path << "\n";
		U64 passed = run.cases.size() - run.failures.size();
		std::cout << "\n" << passed << " passed, " << run.failures.size() << " failed\n";
	}
} // namespace detail

// rat-test [-j <n>] [-q] [case.rat...], -q prints no summary
I32 main(I32 argc, char** argv) {
	U64 jobs = 1;
	B32 quiet = false;
	::detail::SuiteRun run;
	for(I32 i = 1; i < argc; ++i) {
		String arg = argv[i];
		if(arg == "-q")
			quiet = true;
		else if(arg == "-j" && i + 1 < argc)
			jobs = std::strtoull(argv[++i], nullptr, 10);
		else if(arg.rfind("-j", 0) == 0)
			jobs = std::strtoull(arg.c_str() + 2, nullptr, 10);
		else
			run.cases.push_back(arg);
	}
	if(run.cases.empty()) run.cases = ::detail::collectCases();
	if(run.cases.empty()) {
		std::cerr << "rat-test: no case paths given and no case directory found\n";
		return 2;
	}

	List<std::thread> pool;
	for(U64 t = 1; t < std::min<U64>(jobs, run.cases.size()); ++t)
		pool.emplace_back(&::detail::SuiteRun::work, &run);
	run.work();
	for(std::thread& t : pool) t.join();
	if(!quiet) ::detail::printSummary(run);
	if(!run.failures.empty()) return 1;
	return 0;
}
