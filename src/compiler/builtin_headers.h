#pragma once

#include "core.h"

namespace rat::cc {
	namespace detail {
		// src/compiler/headers relative to the running executable
		String includeDirOfSelf();
	} // namespace detail

	const String& builtinIncludeDir();
} // namespace rat::cc
