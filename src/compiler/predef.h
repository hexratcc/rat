#ifndef RAT_CC_PREDEF_H
#define RAT_CC_PREDEF_H

#include "core.h"

namespace rat::cc {
	namespace detail {
		struct Def {
			const C8* name;
			const C8* value;
		};

		void appendDefine(String& out, const C8* name, const C8* value);
		String predefines();
	} // namespace detail

	const String& builtinPredefs();
} // namespace rat::cc

#endif
