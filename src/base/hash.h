#pragma once

#include "core.h"

namespace rat {
	// FNV-1a 64-bit
	constexpr U64 kFnvBasis = 14695981039346656037ull;
	constexpr U64 kFnvPrime = 1099511628211ull;

	inline void hashMix(U64& h, U64 v) {
		h ^= v;
		h *= kFnvPrime;
	}

	constexpr U64 kHashMultiplier = 0x9e3779b97f4a7c15ull; // 2^64 divided by the golden ratio

	inline void hashWord(U64& h, U64 v) {
		h = (h ^ v) * kHashMultiplier;
		h ^= h >> 32;
	}
} // namespace rat
