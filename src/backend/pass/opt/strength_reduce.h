// widens counted loop induction variables to i64

#pragma once

#include "core.h"

#include "ir/opcode.h"
#include "pass/pass.h"

namespace rat {
	struct CompareNode;
	struct IfNode;
	struct Node;
	struct PhiNode;
	struct RegionNode;
	struct Type;

	namespace detail {
		// p = phi(init, p + step), the back edge runs only while the header test holds
		struct CountedIV {
			PhiNode* phi = nullptr;
			U32 recIdx = 0;
			I64 step = 0;
			Opcode ext = Opcode::SExt;			// the test reads p through ext
			Opcode boundExt = Opcode::SExt; // extends the bound, by the order of the test
			CompareNode* test = nullptr;
			I64 bodyTop = 0;	 // greatest p where the test holds
			I64 minOffset = 0; // p + k never wraps for k in [minOffset, maxOffset]
			I64 maxOffset = 0;
		};

		Node* offsetBase(Node* sum, I64& offset);
		B32 isExtOf(Node* n, Node* of, Opcode ext);
		I64 extendValue(I64 v, U32 w, Opcode ext);
		B32 matchLinearIV(CountedIV& iv);
		IfNode* headerIf(RegionNode* header);
		B32 readsIV(Node* operand, PhiNode* p, Opcode orderExt, Opcode& ext);
		I64 boundMax(Node* bound, B32 isSigned);
		B32 dominatesCtrl(Node* dom, Node* ctrl);
		B32 isLoopInvariant(Node* n, Node* entry, U32 depth);
		B32 matchTest(CountedIV& iv);
		B32 proveRange(CountedIV& iv);
		B32 matchExactOffset(const CountedIV& iv, Node* sum, I64& offset);
		List<Pair<Node*, I64>> removableExts(const CountedIV& iv);
		Node* widenValue(Function& fn, Node* n, Opcode ext);
		Node* truncTo(Function& fn, Node* n, Type* type);
	} // namespace detail

	struct StrengthReducePass : FunctionPass {
		U32 runOnFunction(Function& fn, const TargetInfo& target) override;
		static U32 widen(Function& fn, const detail::CountedIV& iv);
	};
} // namespace rat
