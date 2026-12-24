// peephole constant folding and algebraic simplification, applied as local
// graph rewrites in the spirit of parse-time pessimistic peepholes
//
// references:
// - C. Click and M. Paleczny, "A Simple Graph-Based Intermediate
//   Representation", ACM SIGPLAN Workshop on IRs, 1995
// - C. Click, "Combining Analyses, Combining Optimizations", PhD thesis,
//   Rice University, 1995 (peephole rewriting on the sea-of-nodes graph)

#pragma once

#include "core.h"
#include "ir/opcode.h"
#include "pass/pass.h"

namespace rat {
	struct Node;
	struct ConstantNode;
	struct ConvertNode;
	struct PhiNode;
	struct SelectNode;
	struct Type;

	Node* constant(Function& fn, Type* type, I64 value);

	// op of constants a and b of type from, as a value of type to, false when it does not fold
	B32 evalConst(Opcode op, const Type* from, const Type* to, I64 a, I64 b, I64& out);

	namespace detail {
		U64 maskW(I64 v, U32 w);					// zero-extend low w bits
		I64 normalizeConst(I64 v, U32 w); // canonical w-bit representative

		B32 isConstWithValue(Node* n, I64 want);
		inline B32 isZeroConst(Node* n) { return isConstWithValue(n, 0); }
		inline B32 isAllOnesConst(Node* n, U32 w) { return isConstWithValue(n, normalizeConst(-1, w)); }
		I32 pow2Log(Node* n, U32 w);
		B32 matchVarConst(Node* n, Opcode want, Node*& base, I64& c);
		Node* mkBin(Function& fn, Opcode op, Type* ty, Node* x, I64 c, B32 nsw = false);

		// a phi taken to have zero bits while its own inputs are checked
		struct KnownPhi {
			PhiNode* phi;
			U64 zero;
		};

		// a constant inclusive bound on x from a signed or unsigned compare
		struct RangeBound {
			Node* x;
			U64 value; // biased, so signed bounds compare unsigned too
			U64 bias;	 // the sign bit for a signed bound, else 0
			B32 isLower;
		};

		constexpr U32 kKnownZeroDepth = 6;
		constexpr U32 kKnownPhiRounds = 3;
		constexpr U32 kKnownPhiInputs = 8;
		// bits of n known zero, the walk stops at kKnownZeroDepth
		U64 knownZero(Node* n, U32 depth = 0, const KnownPhi* assumed = nullptr);
		U64 knownZeroShift(Opcode op, U64 zero, U32 w, Node* amount);
		U64 knownZeroPhi(PhiNode* phi);
		B32 highBitsZero(Node* n, U32 kept);
		Node* zextOrTrunc(Function& fn, Node* x, Type* ty);
		// input 0 of n when n has opcode op, else null, n may be null
		Node* operandOf(Node* n, Opcode op);

		Node* foldMaskOfTrunc(Function& fn, Type* ty, Node* lhs, Node* rhs);
		Node* foldBitwiseFactor(Function& fn, Opcode op, Type* ty, Node* lhs, Node* rhs);
		B32 matchRangeBound(Node* cmp, RangeBound& bound);
		Node* foldRangeCheck(Function& fn, Node* lhs, Node* rhs);
		Node* foldBinary(Function& fn, Opcode op, Node* lhs, Node* rhs, B32 nsw);
		Node* foldUnary(Function& fn, Opcode op, Node* operand);
		Node* foldCompare(Function& fn, Opcode op, Node* lhs, Node* rhs);
		B32 isNonNullPtr(const Module& mod, Node* n);
		Node* foldPtrCompare(Function& fn, Opcode op, Node* lhs, Node* rhs);
		Node* foldBoolRetest(Function& fn, Opcode op, Node* lhs, ConstantNode* cr);
		Node* foldConvert(Function& fn, Opcode op, Node* operand, Type* destType);
		Node* foldConvertChain(Function& fn, Opcode op, ConvertNode* inner, Type* destType);
		Node* foldSelect(Function& fn, SelectNode* s);
		Node* foldSelectOfBool(Function& fn, Type* ty, Node* cond, Node* t, Node* f);
		Node* boolSource(Node* cond);
		Node* foldSelectOfBit(Function& fn, Node* cond, Node* t, Node* f);
		Node* foldSelectOfTruncs(Function& fn, Node* cond, Node* t, Node* f);
		Node* widenPhi(Function& fn, PhiNode* phi);
		Node* widenPhiTo(Function& fn, PhiNode* phi, Type* wide);
		Node* foldBinaryIdentity(Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, Node* rhs);
		Node* foldSExtMask(Function& fn, Type* ty, Node* lhs, Node* rhs);
		Node* foldRotate(Function& fn, U32 w, Node* lhs, Node* rhs);
		Node* foldBinaryReassoc(
				Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, ConstantNode* cr, B32 nsw);
		Node*
		foldBinaryStrength(Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, Node* rhs, B32 nsw);
		Node* foldShiftOfShift(Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, Node* rhs, B32 nsw);

		// hacker's delight 10-9, magic number for unsigned 32-bit division by d
		struct MagicU32 {
			U32 m;
			U32 s;
			B32 a; // "add" indicator, the 33-bit constant case
		};
		MagicU32 magicU32(U32 d);

		// hacker's delight 10-4, magic number for signed 32-bit division by d
		struct MagicS32 {
			I32 m;
			U32 s;
		};
		MagicS32 magicS32(I32 d);

		Node* buildUDivByConst(Function& fn, Type* ty, Node* x, U32 d);
		Node* buildSDivByConst(Function& fn, Type* ty, Node* x, I32 d);
		Node* buildSDivByPow2(Function& fn, Type* ty, Node* x, U32 w, I32 k);
		Node* buildDivByConst(Function& fn, Opcode op, Type* ty, U32 w, Node* x, ConstantNode* c);

		Node* simplify(Function& fn, Node* n); // dispatch to the matching fold*
	} // namespace detail

	struct FoldPass : FunctionPass {
		U32 runOnFunction(Function& fn, const TargetInfo& target) override;
	private:
		void push(Node* n);
		void pushFresh(Node* root);
	private:
		List<Node*> work;
		List<C8> queued;
		List<Node*> stack;
		U32 fresh = 0;
	};
} // namespace rat
