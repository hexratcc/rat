// superword-level parallelism
//
// references:
// - S. Larsen and S. Amarasinghe, "Exploiting Superword Level Parallelism with
//   Multimedia Instruction Sets", PLDI, 2000
// - C. Click, "Global Code Motion / Global Value Numbering", PLDI, 1995

#pragma once

#include "core.h"

#include "analysis/address.h"
#include "ir/node.h"
#include "ir/opcode.h"
#include "pass/pass.h"

namespace rat {
	namespace detail {
		using TypeSet = U8; // see TypeBit in slp.cpp

		TypeSet typeBits(const Type* type);
		B32 accepts(TypeSet types, const Type* type);
		B32 hasRule(const Node* lane);
		B32 shiftsPastWidth(const Node* shift);
		I32 opCost(const Node* node);
		B32 needsPoolLoad(NodeSpan lanes);

		B32 isMinMax(const Node* node);
		B32 isSameStep(const Node* node, const Node* root);

		B32 isNarrowable(Opcode op);
		B32 isDemotable(const Node* lane, const Node* wide0);
		Opcode narrowOpcode(const Node* wide);
	} // namespace detail

	struct SlpPass : FunctionPass {
		static constexpr U32 kVecBytes = 16; // SSE
		static constexpr U32 kMaxLanes = 16;
		static constexpr U32 kMaxStretch = 64;		 // stores per stretch, compared pairwise
		static constexpr U32 kMaxOps = 64;				 // op tuples tried per seed
		static constexpr U32 kMaxUsers = 64;			 // users markDead looks at
		static constexpr U32 kMaxHops = 16;				 // states forwardStalls and loadsBeforeCall walk
		static constexpr U32 kMaxTerms = 64;			 // terms per reduction
		static constexpr I32 kMinProfit = 2;			 // scalar ops a pack must save
		static constexpr I32 kMinReduceProfit = 1; // of a reduction with no call after its loads

		using Lanes = SmallList<Node*, kMaxLanes>;
		using Terms = SmallList<Node*, 16>;

		// A store of a stretch with its address and size
		struct StoreAccess {
			StoreNode* store = nullptr;
			Addr addr;
			U32 size = 0;
		};

		// A vector node and the scalar lanes it replaces
		struct Vector {
			Lanes lanes;
			Node* node = nullptr;
			I32 cost = 0; // 0 when borrowed from an earlier vector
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
		const List<Node*>& effectsOn(const Node* state);

		// vectors
		List<Node*> tryPack(const List<Lanes>& tuples, Set<const Node*> dead, I32& gain, I32 minProfit);
		static B32 markDead(Node* lane, Set<const Node*>& dead);
		Node* vectorize(const Lanes& lanes);
		Node* wideLoad(const Lanes& lanes);
		Node* windowLoad(const Lanes& window, Type* type);
		B32 loadWindows(const Lanes& lanes, LoadNode* lane0, U16& sel, Lanes& low, Lanes& high);
		void fillHoles(Node** frame, U32 frameSize, LoadNode* lane0);
		void indexLoad(LoadNode* load);
		static U64 loadKey(const Addr& addr, const LoadNode* load);
		U32 slotOf(Node* node, LoadNode* lane0, U32 frameSize);
		B32 forwardStalls(LoadNode* first, U32 bytes);
		B32 callWrites(Node* state, U32 object);
		Node* vectorOp(const Lanes& lanes);
		B32 opFits(const Lanes& lanes, Opcode alt);
		Node* demote(const Lanes& lanes);
		Node* narrowOperand(Node* wide, Type* narrowType);
		Node* matchedInput(Node* lane, Node* lane0, U32 k);
		B32 alike(Node* a, Node* b);
		Node* negOrNot(Opcode op, Type* type, Node* operand);
		Node* blend(const Lanes& lanes, Node* node, Node* other);
		Node* addSubShuffled(const Lanes& lanes);
		static B32 addSubOrder(const Lanes& lanes);
		Type* laneType(const Node* lane);
		Node* gather(const Lanes& lanes);
		Node* addVector(const Lanes& lanes, Node* node, I32 cost);
		void rollback(U32 keep);
	private:
		Function* fn = nullptr;
		U32 ptrBytes = 8;
		AddrCache addrs;				// from loadcanon
		Set<U32> storedObjects; // objects the chains store to, see callWrites
		List<Vector> vectors;		// of the current stretch or reduction
		U32 packStart = 0;			// first vector of the current pack
		U32 budget = 0;					// op tuples left to try
		U32 packedWindows = 0;	// stats, see printStats
		U32 packedReductions = 0;
		List<U32> movedChains; // node id -> 1 + chain of a moved load, from loadcanon
		List<B32> keepsHoists; // per chain, see runOnFunction
		// loads of a state by loadKey, filled at the first hole of the state
		Map<const Node*, Map<U64, List<LoadNode*>>> loadsOn;
		Map<const Node*, List<Node*>> effectsOnState; // see effectsOn
	};
} // namespace rat
