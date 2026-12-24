#pragma once

#include "core.h"

namespace rat {
	enum class Opcode {
#define OP(name, ...) name,
#include "ir/opcodes.inc"
#undef OP
	};

	struct OpcodeInfo {
		const C8* mnemonic;
		B32 isCFG;
		B32 hasSideEffects;
		B32 isCommutative;
		I8 controlInputIndex; // operand slot holding the control (or -1)
		I8 minInputs;
		I8 maxInputs;					// -1 => variadic
		const C8* inputNames; // space separated, the rest are numbered from 0
	};

	const OpcodeInfo& getOpcodeInfo(Opcode op);

	constexpr B32 isBinaryOpcode(Opcode op) { return op >= Opcode::Add && op <= Opcode::FDiv; }
	constexpr B32 isShiftOpcode(Opcode op) { return op >= Opcode::Shl && op <= Opcode::AShr; }
	constexpr B32 isUnaryOpcode(Opcode op) { return op >= Opcode::Neg && op <= Opcode::FAbs; }
	constexpr B32 isCompareOpcode(Opcode op) { return op >= Opcode::Eq && op <= Opcode::FGe; }
	constexpr B32 isIntOrderOpcode(Opcode op) { return op >= Opcode::Slt && op <= Opcode::Ule; }
	// the float compares a minss or maxss implements
	constexpr B32 isFloatOrderOpcode(Opcode op) { return op == Opcode::FLt || op == Opcode::FGt; }
	constexpr B32 isConvertOpcode(Opcode op) { return op >= Opcode::Trunc && op <= Opcode::FPTrunc; }
	constexpr B32 isArithmeticOpcode(Opcode op) {
		return isBinaryOpcode(op) || isUnaryOpcode(op) || isCompareOpcode(op) || isConvertOpcode(op);
	}
	constexpr B32 isExtendOpcode(Opcode op) { return op == Opcode::SExt || op == Opcode::ZExt; }
	constexpr B32 isStackOpcode(Opcode op) {
		return op == Opcode::StackAlloc || op == Opcode::StackSave || op == Opcode::StackRestore;
	}
	constexpr B32 isVectorUtilOpcode(Opcode op) {
		return op >= Opcode::Splat && op <= Opcode::Shuffle;
	}
} // namespace rat
