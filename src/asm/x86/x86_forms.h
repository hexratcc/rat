#ifndef RAT_ASM_X86FORMS_H
#define RAT_ASM_X86FORMS_H

#include "core.h"

#include "x86/x86_mnemonic.h"

namespace rat::x86 {
	struct Operand;

	// SDM operand notation, r/m32 is Rm32, xmm/m64 is XmmM64
	enum class OperandSpec : U8 {
		None,
		Reg8,
		Reg16,
		Reg32,
		Reg64,
		Rm8,
		Rm16,
		Rm32,
		Rm64,
		MAny, // any Mem, sized or not
		M8,
		M16,
		M32,
		M64,
		M80,
		Xmm,
		XmmM32,
		XmmM64,
		XmmM128,
		Imm8,		// -128 to 255
		Simm8,	// -128 to 127, sign-extended to the operand width
		Imm16,	// -32768 to 65535
		Imm32,	// INT32_MIN to UINT32_MAX
		Simm32, // sign-extended to 64 bits
		Imm64,
		Rel32,
		Cl, // Cl and Xmm0 are fixed, matched and never encoded
		Xmm0,
	};

	// the operand index of each field in byte order, 3 is none. See the SDM Op/En in x86_forms.cpp
	struct OpEn {
		U8 opcodeReg;
		U8 reg;
		U8 rm;
		U8 imm;
	};

	struct Form {
		Mn mnemonic;
		OperandSpec specs[3];
		OpEn en;
		U64 opcode;		// prefix, rex and opcode bytes, see x86_forms.inc
		U8 digit = 0; // modrm.reg of the M, MI and MC rows
	};

	Pair<const Form*, const Form*> formsOf(Mn mn);
	// the first form of mn that takes the operands, null when none does
	const Form* formFor(Mn mn, const Operand* const ops[3]);
	String mnName(Mn mn);
} // namespace rat::x86

// In rat detail, an x86 detail would clash in backend files that use namespace x86
namespace rat::detail {
	U32 gpFits(const x86::Operand& o);
	U32 memFits(const x86::Operand& o);
	U32 immFits(I64 value);
	U32 immSize(x86::OperandSpec spec);
	// a bit per OperandSpec the operand matches
	U32 fitMask(const x86::Operand& o);
} // namespace rat::detail

#endif
