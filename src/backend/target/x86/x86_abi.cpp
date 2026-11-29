#include "target/x86/x86_abi.h"

namespace rat {
	const X86CallConv& x86CallConv(OS os) { return os == OS::Windows ? abi::kWin64 : abi::kSysV; }

	X86ArgAssigner::Loc X86ArgAssigner::next(Kind k) {
		if(k == Kind::X87)
			return nextMem(16, 16);
		if(conv.sharedSlots) {
			U32 reg = slot++;
			if(reg < conv.gpArgCount)
				return {(I32)reg, 0};
			return nextMem(8, 8);
		}
		U32& used = k == Kind::Sse ? sseUsed : gpUsed;
		U32 cap = k == Kind::Sse ? conv.sseArgCount : conv.gpArgCount;
		if(used < cap)
			return {(I32)used++, 0};
		return nextMem(8, 8);
	}

	X86ArgAssigner::Loc X86ArgAssigner::nextMem(U32 bytes, U32 align) {
		U32 slotAlign = std::max(align, 8u);
		stackAlign = std::max(stackAlign, slotAlign);
		stackBytes = (U32)alignUp(stackBytes, slotAlign);
		Loc l{-1, stackBytes};
		stackBytes += (U32)alignUp(bytes, 8);
		return l;
	}
} // namespace rat
