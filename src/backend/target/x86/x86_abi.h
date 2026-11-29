#ifndef RAT_TARGET_X86ABI_H
#define RAT_TARGET_X86ABI_H

#include "core.h"

#include "target/target.h"
#include "x86/x86_asm.h"

namespace rat {
	enum class X86VaList : U32 {
		SysV,		 // struct with gp/fp offsets and a register save area
		CharPtr, // plain pointer walking 8-byte home slots (win64)
	};

	struct X86CallConv {
		// argument passing
		const x86::Reg* gpArgs; // integer argument registers, in order
		U32 gpArgCount;
		U32 sseArgCount; // xmm0..n-1
		B32 sharedSlots; // gp/sse arguments draw from one slot sequence (win64)
		B32 x87ByRef;		 // long double passed/returned via hidden pointer (win64)
		// stack frame
		U32 shadowBytes;	 // caller-reserved spill space below outgoing args (win64)
		I32 stackParamOff; // rbp disp of the first incoming stack parameter
		I32 homeOff;			 // rbp disp of the register home area (win64)
		B32 probeStack;		 // touch pages of frames > 4096 to grow the guard page (win64)
		// varargs
		X86VaList vaList;
		B32 alHoldsSseCount; // al = #sse register args at variadic calls (sysv)
		B32 dupSseArgsInGp;	 // mirror sse register args into gp registers (win64)
		U32 gpSaveBytes;		 // sysv va_list register save area geometry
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
		inline constexpr x86::Reg kWin64GpArgs[] = {x86::RCX, x86::RDX, x86::R8, x86::R9};
		inline constexpr x86::Reg kWin64GpCalleeSaved[] = {
				x86::RBX, x86::RSI, x86::RDI, x86::R12, x86::R13, x86::R14, x86::R15};

		constexpr X86CallConv sysv() {
			X86CallConv c{};
			c.gpArgs = kSysVGpArgs;
			c.gpArgCount = 6;
			c.sseArgCount = 8;
			c.stackParamOff = 16;
			c.vaList = X86VaList::SysV;
			c.alHoldsSseCount = true;
			c.gpSaveBytes = 6 * 8;
			c.sseSlotBytes = 16;
			c.regSaveBytes = 6 * 8 + 8 * 16;
			c.gpCalleeSaved = kSysVGpCalleeSaved;
			c.gpCalleeSavedCount = 5;
			c.sseVolatileCount = 16;
			return c;
		}

		constexpr X86CallConv win64() {
			X86CallConv c{};
			c.gpArgs = kWin64GpArgs;
			c.gpArgCount = 4;
			c.sseArgCount = 4;
			c.sharedSlots = true;
			c.x87ByRef = true;
			c.shadowBytes = 32;
			c.stackParamOff = 48;
			c.homeOff = 16;
			c.probeStack = true;
			c.vaList = X86VaList::CharPtr;
			c.dupSseArgsInGp = true;
			c.gpCalleeSaved = kWin64GpCalleeSaved;
			c.gpCalleeSavedCount = 7;
			c.sseVolatileCount = 6;
			return c;
		}

		inline constexpr X86CallConv kSysV = sysv();
		inline constexpr X86CallConv kWin64 = win64();
	} // namespace abi

	const X86CallConv& x86CallConv(OS os);

	// assigns each argument to a register index or a stack offset, in call order
	struct X86ArgAssigner {
		enum class Kind : U32 {
			Int, // gp register or 8-byte stack slot (also x87-by-ref pointers)
			Sse,
			X87, // by-value 16-byte stack slot (sysv long double)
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
		U32 gpUsed = 0, sseUsed = 0; // split-slot counters (sysv)
		U32 slot = 0;								 // shared-slot counter (win64)
		U32 stackBytes = 0;
		U32 stackAlign = 16; // of the stack arguments, above 16 the caller realigns rsp
	};
} // namespace rat

#endif
