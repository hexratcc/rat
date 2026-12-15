#ifndef RAT_TARGET_X86ABI_H
#define RAT_TARGET_X86ABI_H

#include "core.h"

#include "x86/x86_asm.h"

namespace rat {
	struct X86CallConv {
		// argument passing
		const x86::Reg* gpArgs; // integer argument registers, in order
		U32 gpArgCount;
		U32 sseArgCount;	 // xmm0..n-1
		I32 stackParamOff; // rbp disp of the first incoming stack parameter
		// varargs
		U32 gpSaveBytes; // va_list register save area geometry
		U32 sseSlotBytes;
		U32 regSaveBytes;
		// registers
		const x86::Reg* gpCalleeSaved;
		U32 gpCalleeSavedCount;
		U32 sseVolatileCount; // xmm0..n-1 volatile
	};

	namespace abi {
		inline constexpr x86::Reg kSysVGpArgs[] = {
				x86::RDI, x86::RSI, x86::RDX, x86::RCX, x86::R8, x86::R9};
		inline constexpr x86::Reg kSysVGpCalleeSaved[] = {
				x86::RBX, x86::R12, x86::R13, x86::R14, x86::R15};

		constexpr X86CallConv sysv() {
			X86CallConv c{};
			c.gpArgs = kSysVGpArgs;
			c.gpArgCount = 6;
			c.sseArgCount = 8;
			c.stackParamOff = 16;
			c.gpSaveBytes = 6 * 8;
			c.sseSlotBytes = 16;
			c.regSaveBytes = 6 * 8 + 8 * 16;
			c.gpCalleeSaved = kSysVGpCalleeSaved;
			c.gpCalleeSavedCount = 5;
			c.sseVolatileCount = 16;
			return c;
		}

		inline constexpr X86CallConv kSysV = sysv();
	} // namespace abi

	// assigns each argument to a register index or a stack offset, in call order
	struct X86ArgAssigner {
		enum class Kind : U32 {
			Int, // gp register or 8-byte stack slot
			Sse,
			X87, // by-value 16-byte stack slot
		};
		struct Loc {
			I32 reg;			// index into the class's argument registers, or -1 for stack
			U32 stackOff; // byte offset among the stack arguments (valid when reg < 0)
		};

		explicit X86ArgAssigner(const X86CallConv& c)
		: conv(c) {}

		Loc next(Kind k);
		Loc nextMem(U32 bytes, U32 align);

		const X86CallConv& conv;
		U32 gpUsed = 0, sseUsed = 0;
		U32 stackBytes = 0;
		U32 stackAlign = 16; // of the stack arguments, above 16 the caller realigns rsp
	};
} // namespace rat

#endif
