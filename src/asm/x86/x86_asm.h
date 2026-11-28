#ifndef RAT_ASM_X86ASM_H
#define RAT_ASM_X86ASM_H

#include "core.h"

#include "reloc.h"
#include "x86/x86_forms.h"

namespace rat::x86 {
	enum Reg : U8 {
		RAX = 0,
		RCX = 1,
		RDX = 2,
		RBX = 3,
		RSP = 4,
		RBP = 5,
		RSI = 6,
		RDI = 7,
		R8 = 8,
		R9 = 9,
		R10 = 10,
		R11 = 11,
		R12 = 12,
		R13 = 13,
		R14 = 14,
		R15 = 15,
	};

	enum Cc : U8 {
		CC_B = 0x2,
		CC_AE = 0x3,
		CC_E = 0x4,
		CC_NE = 0x5,
		CC_BE = 0x6,
		CC_A = 0x7,
		CC_P = 0xa,
		CC_NP = 0xb,
		CC_L = 0xc,
		CC_LE = 0xe,
	};

	// [base + index*(1<<scaleLog2) + disp], an rsp index means none as in the sib byte
	struct Mem {
		Reg base;
		I32 disp = 0;
		Reg index = RSP;
		U8 scaleLog2 = 0;
		U8 rip = false;
	};

	Mem indexedMem(Reg base, Reg index, U32 scaleLog2, I32 disp);

	enum class OperandKind : U8 {
		None,
		Gp,
		Xmm,
		Mem,
		Imm,
		Rel,
	};

	struct Operand {
		OperandKind kind = OperandKind::None;
		U8 width = 0; // bytes, 10 for m80, 0 for an unsized Mem
		U8 reg = 0;		// Gp or Xmm number
		Mem mem{};
		I64 value = 0;									// Imm
		const String* symbol = nullptr; // rip Mem or Rel target, null means patched later
	};
	inline constexpr Operand kNoOperand{};

	Operand gp(Reg r, U32 width);
	Operand r8(Reg r);
	Operand r32(Reg r);
	Operand r64(Reg r);
	Operand xmm(U32 n);
	Operand imm(I64 value);
	// width 0 leaves it unsized, for lea
	Operand ptr(const Mem& mem, U32 width = 0);
	Operand byte(const Mem& mem);
	Operand word(const Mem& mem);
	Operand dword(const Mem& mem);
	Operand qword(const Mem& mem);
	Operand tword(const Mem& mem);
	// [rip + disp32], patched later or a Pc32 reloc on sym
	Operand ripMem(U32 width = 0);
	Operand ripSym(const String& sym, U32 width = 0);
	// rel32, patched later or a Plt32 reloc on sym
	Operand rel32();
	Operand relSym(const String& sym);

	constexpr Mn jcc(U8 cc) { return (Mn)((U32)Mn::Jo + cc); }
	constexpr Mn setcc(U8 cc) { return (Mn)((U32)Mn::Seto + cc); }
	constexpr Mn cmovcc(U8 cc) { return (Mn)((U32)Mn::Cmovo + cc); }
	constexpr Mn prefetchMn(U32 hint) {
		assert(hint <= 3 && "prefetch hint 0 to 3");
		return (Mn)((U32)Mn::Prefetchnta + hint);
	}
	constexpr Mn pmovzxMn(Mn pmovsx) {
		assert(pmovsx >= Mn::Pmovsxbd && pmovsx <= Mn::Pmovsxdq && "a pmovsx");
		return (Mn)((U32)pmovsx + 4);
	}
	// wordShift is psllw, psrlw or psraw, picks its w, d or q form
	constexpr Mn laneShift(Mn wordShift, U32 laneBits) {
		assert((laneBits == 16 || laneBits == 32 || laneBits == 64) && "16, 32 or 64 bit lanes");
		assert((wordShift != Mn::Psraw || laneBits < 64) && "no psraq");
		return (Mn)((U32)wordShift + laneBits / 32);
	}
	// ps heads the family, picks ps, pd, ss or sd
	constexpr Mn fpMn(Mn ps, B32 isVec, U32 laneBytes) {
		return (Mn)((U32)ps + (isVec ? 0 : 2) + (laneBytes == 8));
	}
	// the ss or sd form by width, see x86_mnemonic.h
	constexpr Mn scalarMn(Mn ss, U32 width) { return (Mn)((U32)ss + (width != 4)); }
	constexpr Mn xmmMove(U32 width) {
		assert((width == 4 || width == 8 || width == 16) && "4, 8 or 16 byte xmm moves");
		if(width == 16)
			return Mn::Movups;
		return width == 4 ? Mn::Movss : Mn::Movsd;
	}

	struct Asm {
		List<U8>& code;
		List<AsmReloc>& relocs;

		Asm(List<U8>& c, List<AsmReloc>& r)
		: code(c),
			relocs(r) {}

		U32 here() const;
		void d32(U32 v);
		// multi-byte nops up to the next multiple of a
		void alignNop(U32 a);

		// Intel order, see formFor
		void emit(Mn mn,
							const Operand& op0 = kNoOperand,
							const Operand& op1 = kNoOperand,
							const Operand& op2 = kNoOperand);
		// emit, returns the offset of the trailing rel32 or rip disp32 to patch
		U32 emitPatchable(Mn mn, const Operand& op0, const Operand& op1 = kNoOperand);

		void patchRel32(U32 dispAt, U32 target);
	private:
		void b(U8 v);
		void encode(const Form& form, const Operand* const ops[4]);
		static B32 needsRex8(const Operand& o);
		static U32 rmRex(const Operand& rm);
		void opcode(U64 bytes, U32 rex, U32 lowReg);
		void modrm(U32 regField, const Operand& rm, U32 immBytes);
		void modrmMem(U32 reg, const Mem& mem);
		void immediate(const Operand& o, U32 bytes);
	};
} // namespace rat::x86

#endif
