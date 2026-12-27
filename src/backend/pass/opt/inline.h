// function inlining: replace a call to a small, non-recursive function with a
// clone of the callee's body, splicing the callee's control and memory edges
// into the caller and merging its returns at the call's continuation
// constant arguments that kill callee nodes, and an internal callee's one call, raise the budget
// a call of sqrt or fabs that the module does not define becomes an fsqrt or fabs node
//
// references:
// - C. Click and M. Paleczny, "A Simple Graph-Based Intermediate
//   Representation", ACM SIGPLAN Workshop on IRs, 1995
// - S. Muchnick, "Advanced Compiler Design and Implementation", 1997, ch. 15

#pragma once

#include "core.h"
#include "ir/opcode.h"
#include "pass/pass.h"

namespace rat {
	struct Node;
	struct CallNode;

	struct InlinePass : FunctionPass {
		static constexpr U32 kInlineNodeBudget = 96;			 // max callee size to inline
		static constexpr U32 kDiscountedBudget = 125;			 // max callee size less its dead nodes
		static constexpr U32 kSingleCallSiteBudget = 200;	 // max size of a callee called only here
		static constexpr U32 kMaxDiscountRatio = 3;				 // larger callees skip the dead node estimate
		static constexpr U32 kRecursiveFrameBytes = 256;	 // max callee frame in a recursive caller
		static constexpr U32 kMaxInlinesPerFunction = 256; // per-caller fuel
		static constexpr U32 kCallerGrowthBudget = 768;		 // max nodes a caller may gain

		void beginModule(Module&, const CallGraph& callGraph) override { graph = &callGraph; }
		U32 runOnFunction(Function& caller, const TargetInfo& target) override;
		B32 onlyReadsFunction() const override { return false; } // reads callees
	private:
		struct Merged {
			Node* ctrl;
			Node* mem;
			Node* val;
		};

		struct NodeEstimate {
			I64 value = 0;			 // when known
			U32 droppedUses = 0; // users found dead
			B32 known = false;
			B32 dead = false;
		};

		static B32 isStartProj(const Function& callee, Node* n);
		static B32 isBodyNode(const Function& callee, Node* n);
		static Node* incomingForStartProj(CallNode* call, U32 startProjIdx);
		B32 shouldInline(const Function& caller, CallNode* call, Function* callee);
		U32 frameBytes(const Function& callee) const;
		B32 fitsBudget(CallNode* call, B32 cloned, const Function& callee);
		U32 deadNodeEstimate(CallNode* call, const Function& callee);
		void setKnown(Node* n, I64 value);
		B32 knownConstant(Node* n, I64& value) const;
		B32 evalConstant(Node* n, I64& value) const;
		void propagateConstants();
		void markDead(Node* n);
		B32 isDead(Node* n) const;
		B32 regionDies(Node* region) const;
		void killUntakenArms();
		void dropUse(Node* n);
		void dropPhiInputs(Node* pred);
		B32 isDroppedPhiInput(Node* n, U32 k) const;
		void killUnusedValues();
		Node* mapped(Node* key) const;
		Node* resolve(Node* n) const;
		B32 cloneBody(Function& caller, CallNode* call, Function& callee);
		void wireClones(Function& callee);
		Merged mergeReturns(Function& caller, const Function& callee);
		static void replaceCall(Function& caller, CallNode* call, const Merged& m);
		void inlineDebug(Function& caller, CallNode* call, const Function& callee);
		static Node* lastEffect(Node* mem);
		static Node* saveStack(Function& caller, CallNode* call, const Function& callee);
		B32 inlineCallSite(Function& caller, CallNode* call, Function& callee);
		static B32 mathOpcode(const CallNode* call, Opcode& op);
		B32 inlineMathCall(Function& caller, CallNode* call);
	private:
		const CallGraph* graph = nullptr; // of the current module run
		U32 ptrBytes = 8;

		// scratch reused across call sites
		List<Node*> cloneMap; // callee node id -> caller node
		List<CallNode*> worklist;
		List<Node*> ctrls, mems, vals;

		// dead node estimate scratch
		List<NodeEstimate> estimates; // per callee node id
		List<Node*> known, dead;			// in discovery order
	};
} // namespace rat
