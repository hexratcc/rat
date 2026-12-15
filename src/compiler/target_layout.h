#ifndef RAT_CC_TARGETLAYOUT_H
#define RAT_CC_TARGETLAYOUT_H

#include "core.h"

namespace rat::cc {
	struct TargetLayout {
		U32 ptrBytes = 8;
		U32 longBits = 64;
		U32 wcharBytes = 4;
	};
} // namespace rat::cc

#endif
