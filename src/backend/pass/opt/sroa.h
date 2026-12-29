// scalar replacement of aggregates, a frame slot only loaded and stored at constant offsets becomes
// one SSA value per loaded byte range. loads read the last store found by a walk back over memory
// states, with data phis where memory phis merge. the stores and the slot go away
//
// references:
// - M. Braun, S. Buchwald, S. Hack, R. Leissa, C. Mallon and A. Zwinkau, "Simple and Efficient
//   Construction of Static Single Assignment Form", Compiler Construction (CC), 2013
// - S. Muchnick, "Advanced Compiler Design and Implementation", 1997, ch. 12.2 (scalar replacement)

#pragma once

#include "core.h"
#include "pass/pass.h"

namespace rat {
	struct AllocNode;
	struct DebugBody;
	struct DebugType;
	struct LoadNode;
	struct Node;
	struct PhiNode;
	struct StoreNode;
	struct Type;

	namespace detail {
		// the call or asm of a proj, else mem itself
		Node* effectOf(Node* mem);
		// the store, call or asm that made mem, null when none did
		Node* effectBefore(Node* mem);
		// the one value phi merges besides itself, null when there are two
		Node* trivialPhiValue(PhiNode* phi);
		B32 onlyBitcastTo(const Node* n, const Type* type);
		// the int, float, pointer or enum under typedefs and qualifiers, else null
		const DebugType* scalarOf(const DebugType* type);
	} // namespace detail

	struct SroaPass : FunctionPass {
		static constexpr U32 kMaxAccesses = 256; // loads and stores per slot
		static constexpr U32 kMaxWalk = 256;		 // memory states per walk between phis
		static constexpr U32 kMaxPhiDepth = 256; // nested memory phis per walk

		U32 runOnFunction(Function& fn, const TargetInfo& target) override;
	private:
		// a load, store or alloc of a candidate slot
		struct Access {
			U32 slot = ~0u; // candidate index, ~0u for any other node
			I64 offset = 0;
			U32 size = 0;
			U32 slice = ~0u;			 // loads only
			Node* value = nullptr; // loads only, the value it reads
		};

		// a byte range a load reads, it becomes one SSA value
		struct Slice {
			U32 slot;
			I64 offset;
			U32 size;
			Type* type; // the first float access type, else the first load type
		};

		// a memory phi whose inputs all read one value of the slot, it binds the var there
		struct Merge {
			PhiNode* memPhi;
			Node* value;
		};

		// a candidate frame slot, its accesses and the nodes its walks made
		struct Slot {
			AllocNode* alloc = nullptr;
			List<LoadNode*> loads;
			List<StoreNode*> stores;
			List<PhiNode*> phis;
			List<Node*> bitcasts;
			List<Merge> merges;
			U32 sliceBegin = 0, sliceEnd = 0; // its range of slices
			B32 rejected = false;
		};

		void collectSlots(Function& fn);
		B32 collectUses(Node* ptr, I64 offset, U32 slot, U32 depth);
		B32 accessFits(const Type* type, I64 offset, U32 slot) const;
		B32 joinType(Slice& slice, Type* type);
		B32 slicesFit(U32 slot);
		U32 sliceOf(U32 slot, LoadNode* load);
		B32 storeFits(U32 slot, StoreNode* store);
		void resolve(Function& fn, U32 slot);
		Node* valueAt(Function& fn, Node* mem, U32 sliceIndex, U32 depth); // null rejects the slot
		Node* phiValue(Function& fn, PhiNode* memPhi, U32 sliceIndex, U32 depth);
		PhiNode* makePhi(Function& fn, PhiNode* memPhi, U32 sliceIndex);
		Node* coerce(Function& fn, Node* value, Type* type, U32 slot);
		Node* finalValue(Node* value) const;
		U32 commit(Function& fn);
		void removeStore(Function& fn, StoreNode* store);
		void removeTrivialPhis();
		void uncastStoredValues();
		void retypeLoads(Function& fn);
		void rebindDebugVars(Function& fn);
		Type* wholeSlotType(U32 slot, const DebugType* varType) const;
		void bindPromoted(DebugBody& dbg, U32 slot, U32 inst, Type* type);
		U32 storeDepth(U32 slot, StoreNode* store) const;
	private:
		List<Slot> slots;
		List<Slice> slices;
		List<Access> accessOf;	// node id -> its access
		Map<U64, Node*> phiOf;	// memory phi id << 32 | slice -> value, null while walked
		List<PhiNode*> phiWork; // phis that may be trivial
		U32 ptrBytes = 8;
	};
} // namespace rat
