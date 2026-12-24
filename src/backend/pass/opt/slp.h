// superword-level parallelism
//
// references:
// - S. Larsen and S. Amarasinghe, "Exploiting Superword Level Parallelism with
//   Multimedia Instruction Sets", PLDI, 2000
// - C. Click, "Global Code Motion / Global Value Numbering", PLDI, 1995

#pragma once

#include "core.h"

#include "analysis/address.h"
#include "ir/function.h"
#include "ir/node.h"
#include "ir/type.h"
#include "pass/opt/slp_memory.h"
#include "pass/pass.h"

namespace rat {
	namespace detail {
		using TypeSet = U8; // see TypeBit in slp.cpp

		TypeSet typeBits(const Type* type);
		B32 accepts(TypeSet types, const Type* type);
		B32 hasRule(const Node* lane);
		B32 shiftsPastWidth(const Node* shift);
		U32 packedInputCount(Opcode op);
		I32 opCost(const Node* node);
		B32 needsPoolLoad(NodeSpan lanes);

		B32 isMinMax(const Node* node);
		B32 feedsMinMax(const Node* compare);
		B32 isSameStep(const Node* node, const Node* root);

		B32 isNarrowable(Opcode op);
		B32 isDemotable(const Node* lane, const Node* wide0);
		Opcode narrowOpcode(const Node* wide);

		B32 readSameState(const LoadNode* a, const LoadNode* b);
	} // namespace detail

	struct SlpPass : FunctionPass {
		static constexpr U32 kVecBytes = 16; // SSE
		static constexpr U32 kMaxLanes = 16;
		static constexpr U32 kMaxStretch = 64;		 // stores per stretch, compared pairwise
		static constexpr U32 kMaxOps = 64;				 // op tuples tried per root tuple
		static constexpr U32 kMaxUsers = 64;			 // users markDead looks at
		static constexpr U32 kMaxTerms = 64;			 // terms per reduction
		static constexpr I32 kMinProfit = 2;			 // scalar ops a pack must save
		static constexpr I32 kMinReduceProfit = 1; // of a reduction with no call after its loads

		using Lanes = SmallList<Node*, kMaxLanes>;
		using LaneIndices = SmallList<U32, kMaxLanes>;
		using Operands = SmallList<Node*, 3>;
		using Terms = SmallList<Node*, 16>;
		using StoreAccess = SlpMemory::StoreAccess;

		struct Vector {
			Lanes lanes;
			Node* node = nullptr;
			I32 cost = 0; // 0 for a node that is already paid for
		};

		// The loads around lane 0, one slot per element, see findWindows
		struct LoadFrame {
			static constexpr U32 kMaxSlots = 4 * kMaxLanes - 1;

			U32 slotCount() const { return 4 * laneCount - 1; } // fits any two windows around lane 0
			U32 middle() const { return slotCount() / 2; }			// slot of lane 0
			B32 place(LoadNode* load, const Addr& addr);

			B32 hasHole() const;
			B32 hasTwoWindows() const { return width > laneCount; }
			LoadNode* first() const { return cast<LoadNode>(loads[start]); }
			U32 byteSize() const { return width * (U32)laneBytes; }
			Lanes window(U32 index) const;
			B32 canShuffle() const;

			LoadNode* lane0 = nullptr;
			Addr addr0;
			I64 laneBytes = 0;
			U32 laneCount = 0;
			LaneIndices slots;
			Node* loads[kMaxSlots] = {}; // per slot, null for a hole
			U32 start = 0;							 // first slot of the windows
			U32 width = 0;							 // slots of one or two windows
		};
	public:
		void printStats(const Module& module, std::ostream& os) const override;
		U32 runOnFunction(Function& function, const TargetInfo& target) override;
	private:
		// stores
		B32 packChain(const List<StoreNode*>& chain);
		void packStretch(List<StoreAccess>& stretch);
		static B32 byAddress(const StoreAccess& a, const StoreAccess& b);
		B32 packWindow(const StoreAccess* window, U32 count);
		void keepLaneHoists();

		// reductions
		void packReduction(Node* root);
		static Terms flatten(Node* root, Terms& steps);
		Node* foldLanes(Node* root, const List<Node*>& termVectors, const Terms& terms);
		Node* combine(Node* root, Node* a, Node* b);
		B32 loadsBeforeCall();

		U32 byteSize(const Type* type) const { return memory.byteSize(type); }
		Type* laneType(const Node* lane) const;
		Type* vectorType(Type* lane, U32 count) const { return fn->types().getVec(lane, count); }
		Node* shuffle(Node* first, Node* second, const LaneIndices& sources);

		// vectors
		List<Node*> tryPack(const List<Lanes>& tuples, Set<const Node*> dead, I32& gain, I32 minProfit);
		static B32 markDead(Node* lane, Set<const Node*>& dead);
		Node* vectorize(const Lanes& lanes);
		Node* findVector(const Lanes& lanes);
		Node* addVector(const Lanes& lanes, Node* node, I32 cost);
		void rollback(U32 keep);
		B32 takeBudget();

		// loads
		Node* wideLoad(const Lanes& lanes);
		Node* splatLoad(const Lanes& lanes);
		Node* windowLoad(const Lanes& window);
		LoadNode* loadLike(LoadNode* load, Type* type);
		B32 placeLanes(const Lanes& lanes, LoadFrame& frame);
		B32 findWindows(LoadFrame& frame);
		void fillHoles(LoadFrame& frame);

		// ops
		Node* vectorOp(const Lanes& lanes);
		static Opcode otherOpcode(const Lanes& lanes);
		B32 opFits(const Lanes& lanes, Opcode other) const;
		B32 packsOnlyAsMinMax(const Lanes& lanes) const;
		Operands vectorizeOperands(const Lanes& lanes, B32 mixed);
		Lanes operandLanes(const Lanes& lanes, U32 k, B32 mixed);
		B32 swapsSides(const Node* lane, const Node* lane0);
		B32 alike(Node* a, Node* b);
		Node* negOrNot(const Lanes& lanes, Node* operand);
		Node* blend(const Lanes& lanes, Opcode other, const Operands& inputs);
		Node* addSubShuffled(const Lanes& lanes);
		static B32 isAddSub(const Lanes& lanes);
		static Lanes toAddSubOrder(const Lanes& lanes);
		Node* demote(const Lanes& lanes);
		Operands vectorizeNarrowed(const Lanes& lanes);
		Node* narrowOperand(Node* wide, Type* narrowType);
		Node* gather(const Lanes& lanes);
	private:
		Function* fn = nullptr;
		U32 ptrBytes = 8;
		SlpMemory memory;
		List<Vector> vectors;	 // of the current stretch or reduction
		U32 packStart = 0;		 // first vector of the current pack
		U32 budget = 0;				 // op tuples left to try
		U32 packedWindows = 0; // stats, see printStats
		U32 packedReductions = 0;
		List<U32> movedChains; // node id -> 1 + chain of a moved load, from loadcanon
		List<B32> keepsHoists; // per chain, see runOnFunction
	};
} // namespace rat
