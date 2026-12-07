#ifndef RAT_IR_OPCODE_H
#define RAT_IR_OPCODE_H

#include "core.h"

namespace rat {
	enum class Opcode {
		// control / structural
		Start,
		Stop,
		Return,
		Region,
		If,
		Proj,
		Phi,

		// constants
		Constant,

		// binary arithmetic / logic
		Add,
		Sub,
		Mul,
		SDiv,
		UDiv,
		SRem,
		URem,
		And,
		Or,
		Xor,
		Shl,
		LShr,
		AShr,
		Rotl,
		Rotr,
		// floating-point arithmetic
		FAdd,
		FSub,
		FMul,
		FDiv,

		// unary
		Neg,
		Not,
		// bit counts
		Clz,
		Ctz,
		Popcnt,
		Bswap,
		FNeg,
		FSqrt,
		FAbs,

		// comparisons
		Eq,
		Ne,
		Slt,
		Sle,
		Ult,
		Ule,
		// floating-point comparisons
		FEq,
		FNe,
		FLt,
		FLe,
		FGt,
		FGe,

		// conversions
		Trunc,
		SExt,
		ZExt,
		// int<->float and float<->float conversions
		SIToFP,
		UIToFP,
		FPToSI,
		FPToUI,
		FPExt,
		FPTrunc,

		// memory
		Load,
		Store,

		// calls
		Call,

		// assembly
		Asm,

		// storage, a pointer to a module global or a fixed-size frame slot
		Global,
		Alloc,

		// dynamic stack
		StackAlloc,
		StackSave,
		StackRestore,

		// multi-way branch, control and selector in, one control proj per slot, the selector
		// must be in [0, slots) (emitter guards it)
		Switch,

		// vector lane ops
		Splat,
		Extract,
		Pack,
		Shuffle,

		// branch-free choice
		Select,
	};

	enum class OpClass : U8 {
		None,
		Binary,
		Unary,
		Compare,
		Convert,
	};

	struct OpcodeInfo {
		const C8* mnemonic;
		B32 isCFG;
		B32 hasSideEffects;
		B32 isCommutative;
		I8 controlInputIndex; // operand slot holding the control (or -1)
		I8 minInputs;
		I8 maxInputs; // -1 => variadic
		OpClass opClass;
		const C8* inputNames; // space separated, the rest are numbered from 0
	};

	const OpcodeInfo& getOpcodeInfo(Opcode op);
	const C8* getOpcodeMnemonic(Opcode op);
	OpClass getOpClass(Opcode op);

	constexpr B32 isBinaryOpcode(Opcode op) { return op >= Opcode::Add && op <= Opcode::FDiv; }
	constexpr B32 isShiftOpcode(Opcode op) { return op >= Opcode::Shl && op <= Opcode::AShr; }
	constexpr B32 isUnaryOpcode(Opcode op) { return op >= Opcode::Neg && op <= Opcode::FAbs; }
	constexpr B32 isCompareOpcode(Opcode op) { return op >= Opcode::Eq && op <= Opcode::FGe; }
	// the float compares a minss or maxss implements
	constexpr B32 isFloatOrderOpcode(Opcode op) { return op == Opcode::FLt || op == Opcode::FGt; }
	constexpr B32 isConvertOpcode(Opcode op) { return op >= Opcode::Trunc && op <= Opcode::FPTrunc; }
	constexpr B32 isArithmeticOpcode(Opcode op) {
		return isBinaryOpcode(op) || isUnaryOpcode(op) || isCompareOpcode(op) || isConvertOpcode(op);
	}
	constexpr B32 isStackOpcode(Opcode op) {
		return op == Opcode::StackAlloc || op == Opcode::StackSave || op == Opcode::StackRestore;
	}
	constexpr B32 isVectorUtilOpcode(Opcode op) {
		return op >= Opcode::Splat && op <= Opcode::Shuffle;
	}
} // namespace rat

#endif
