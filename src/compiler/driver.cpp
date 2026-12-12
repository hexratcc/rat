#include "driver.h"

#include "builtin_headers.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <unistd.h>
#ifdef __linux__
#include <sys/mman.h>
#endif

namespace rat::cc {
	namespace detail {
		// built before main, so it outlives the atexit handler
		static List<String> gTempObjects;

		String escapeDepPath(const String& path) {
			String out;
			for(C8 c : path) {
				if(c == ' ' || c == '#')
					out += '\\';
				if(c == '$')
					out += '$';
				out += c;
			}
			return out;
		}

#ifdef __linux__
		// vm.memfd_noexec needs MFD_EXEC, older kernels reject it
		I32 createExecMemfd() {
#ifdef MFD_EXEC
			I32 fd = memfd_create("ratcc-run", MFD_CLOEXEC | MFD_EXEC);
			if(fd >= 0 || errno != EINVAL)
				return fd;
#endif
			return memfd_create("ratcc-run", MFD_CLOEXEC);
		}
#endif
	} // namespace detail

	B32 isSourceInput(const String& path) {
		return path == "-" || std::filesystem::path(path).extension() == ".c";
	}

	String objectNameOf(const String& source) {
		return std::filesystem::path(source).stem().string() + ".o";
	}

	B32 writeDepFile(const DepFileOptions& deps,
									 const String& object,
									 const String& source,
									 const List<String>& headers,
									 String& err) {
		List<String> kept;
		const String& builtinDir = builtinIncludeDir();
		for(const String& header : headers)
			if(!deps.skipBuiltinHeaders || header.rfind(builtinDir, 0) != 0)
				kept.push_back(detail::escapeDepPath(header));
		String target = deps.target.empty() ? detail::escapeDepPath(object) : deps.target;
		String text = target + ": " + detail::escapeDepPath(source);
		for(const String& header : kept)
			text += " \\\n " + header;
		text += "\n";
		if(deps.phonyHeaders)
			for(const String& header : kept)
				text += "\n" + header + ":\n";
		String path = deps.path;
		if(path.empty())
			path = std::filesystem::path(object).replace_extension(".d").string();
		std::ofstream file(path);
		if(file << text)
			return true;
		err = "cannot write '" + path + "'";
		return false;
	}

	B32 makeTempObject(String& path, String& err) {
		const C8* dir = std::getenv("TMPDIR");
		path = String(dir && *dir ? dir : "/tmp") + "/ratcc-XXXXXX.o";
		I32 fd = mkstemps(path.data(), 2);
		if(fd < 0) {
			err = "cannot create '" + path + "'";
			return false;
		}
		close(fd);
		if(detail::gTempObjects.empty())
			std::atexit(removeTempObjects);
		detail::gTempObjects.push_back(path);
		return true;
	}

	void removeTempObjects() {
		for(const String& path : detail::gTempObjects)
			std::remove(path.c_str());
		detail::gTempObjects.clear();
	}

	void removeFailedOutput(const String& path) {
		std::error_code ec;
		if(std::filesystem::is_regular_file(path, ec))
			std::remove(path.c_str());
	}

	void linkAndRun(LinkOptions& link, const List<String>& programArgs, String& err) {
#ifdef __linux__
		I32 fd = detail::createExecMemfd();
		if(fd < 0) {
			err = String("memfd_create failed, ") + std::strerror(errno);
			return;
		}
		link.output = "/proc/self/fd/" + std::to_string(fd);
		B32 linked = rat::link(link, err);
		removeTempObjects(); // exec skips atexit
		if(!linked)
			return;
		List<C8*> argv;
		for(const String& arg : programArgs)
			argv.push_back(const_cast<C8*>(arg.c_str()));
		argv.push_back(nullptr);
		fexecve(fd, argv.data(), environ);
		err = String("cannot run the linked program, ") + std::strerror(errno);
#else
		err = "-run needs Linux";
#endif
	}
} // namespace rat::cc
