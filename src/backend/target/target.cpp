#include "target/target.h"

#include "target/x86/x86_abi.h"

namespace rat {
	using namespace x86;

	namespace detail {
		RegClass gpRegClass(const X86CallConv& conv) {
			constexpr Reg kCandidates[] = {RAX, RCX, RDX, RBX, RSI, RDI, R8, R9, R12, R13, R14, R15};
			PhysReg gp = X86Target::kGpBase;
			RegClass c;
			U32 calleeSavedBits = 0;
			for(U32 i = 0; i < conv.gpCalleeSavedCount; ++i) {
				c.calleeSaved.push_back(gp + conv.gpCalleeSaved[i]);
				calleeSavedBits |= 1u << conv.gpCalleeSaved[i];
			}
			// caller-saved first
			for(U32 wantCalleeSaved = 0; wantCalleeSaved < 2; ++wantCalleeSaved)
				for(Reg r : kCandidates)
					if(((calleeSavedBits >> r) & 1) == wantCalleeSaved)
						c.allocatable.push_back(gp + r);
			c.scratch = {gp + R10, gp + R11};
			return c;
		}

		RegClass fpRegClass(const X86CallConv& conv) {
			PhysReg xmm = X86Target::kXmmBase;
			RegClass c;
			for(U32 i = 0; i + 2 < conv.sseVolatileCount; ++i)
				c.allocatable.push_back(xmm + i);
			c.scratch = {xmm + conv.sseVolatileCount - 2, xmm + conv.sseVolatileCount - 1};
			c.spillBytes = 16; // an xmm vreg may hold a full 128-bit vector
			return c;
		}
	} // namespace detail

	X86Target::X86Target() {
		info.classes = {detail::gpRegClass(abi::kSysV), detail::fpRegClass(abi::kSysV)};
	}

	RegAllocHooks TargetInfo::regAllocHooks() const { return {}; }
} // namespace rat
