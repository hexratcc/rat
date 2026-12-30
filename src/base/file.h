#pragma once

#include "core.h"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace rat {
	constexpr U64 kReadSlack = 64; // room for the newline and padding that the lexer appends

	template <typename Bytes> B32 readAll(I32 fd, Bytes& out) {
		struct stat info;
		if(fstat(fd, &info) != 0) return false;
		out.resize((U64)info.st_size + kReadSlack);
		U64 size = 0;
		I64 count = 0;
		do {
			if(size == out.size()) out.resize(2 * size);
			count = read(fd, out.data() + size, out.size() - size);
			if(count > 0) size += (U64)count;
		} while(count > 0 && size != (U64)info.st_size);
		out.resize(size);
		return count >= 0;
	}

	template <typename Bytes> B32 readFile(const String& path, Bytes& out) {
		I32 fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
		if(fd < 0) return false;
		B32 ok = readAll(fd, out);
		close(fd);
		return ok;
	}
} // namespace rat
