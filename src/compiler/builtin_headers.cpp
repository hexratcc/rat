#include "builtin_headers.h"

#include <filesystem>

namespace rat::cc {
	namespace detail {
		String includeDirOfSelf() {
			namespace fs = std::filesystem;
			std::error_code ec;
			fs::path exe = fs::read_symlink("/proc/self/exe", ec); // empty on error
			fs::path headers = exe.parent_path() / ".." / "src" / "compiler" / "headers";
			return headers.lexically_normal().generic_string();
		}
	} // namespace detail

	const String& builtinIncludeDir() {
		static const String dir = detail::includeDirOfSelf();
		return dir;
	}
} // namespace rat::cc
