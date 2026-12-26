// global code motion: recover a CFG and place each floating node into a basic
// block, hoisting out of loops where legal and otherwise sinking toward uses
//
// references:
// - C. Click, "Global Code Motion / Global Value Numbering", PLDI, 1995
// - T. Lengauer and R. E. Tarjan, "A Fast Algorithm for Finding Dominators
//   in a Flowgraph", ACM TOPLAS, 1979

#pragma once

#include "core.h"

#include "ir/node.h"
#include "pass/opt/load_canon.h"

#include <map>

namespace rat {
	struct AliasAnalysis;
	struct Function;

	namespace detail {
		B32 storeMayAliasLoad(const AliasAnalysis& aa, const StoreNode* st, const LoadNode* ld);
		B32 earlierId(const Node* a, const Node* b);
	} // namespace detail

	struct Schedule {
		enum class TermKind {
			Return, // block ends in a return
			Branch, // block ends in a two-way If, succs are then and else
			Goto,		// block falls through to a single successor region
			Switch, // block ends in a multi-way branch, one succ per slot
		};

		struct Block {
			Node* head = nullptr; // region, entry control proj, or if proj
			TermKind term = TermKind::Return;
			Node* termNode = nullptr; // the return, if or switch node (null for a goto)
			SmallList<I32, 2> succs;	// see TermKind
			I32 gotoPredIdx = -1;			// which predecessor slot of the goto successor this edge is
			B32 mayExit = false;			// a call or asm in it may not return

			I32 idom = -1;				 // immediate dominator (entry dominates itself)
			I32 domDepth = 0;			 // depth in the dominator tree
			I32 loopDepth = 0;		 // number of natural loops containing this block
			I32 minDepthAbove = 0; // least loopDepth on the idom path up to entry
		};

		// without placeNodes only blocks, dominators and loop depth
		explicit Schedule(const Function& fn, B32 placeNodes = true);

		I32 numBlocks() const { return (I32)blocks.size(); }
		const Block& block(I32 b) const { return blocks[b]; }
		const List<I32>& rpo() const { return rpoOrder; }
		NodeSpan phis(I32 b) const;
		NodeSpan nodes(I32 b) const;
		const List<Node*>& allocNodes() const { return allocs; }

		I32 blockOf(const Node* n) const { return n ? nodeBlock[n->getId()] : -1; }
		I32 anchorBlock(const Node* ctrl) const;

		U32 predCount(I32 b) const { return (U32)(predStart[b + 1] - predStart[b]); }
		B32 dominates(I32 a, I32 b) const;

		static B32 isFloating(const Node* n);
		static B32 mayTrap(const Node* n);
	private:
		struct BlockEnd {
			Node* ifTerm = nullptr;
			Node* retTerm = nullptr;
			Node* gotoRegion = nullptr;
			I32 gotoIdx = -1;
		};

		I32 blockOfHead(const Node* head) const { return head ? headIndex[head->getId()] : -1; }
		I32 headBlock(const Node* head) const;

		void buildBlocks();
		void scanNodes();
		void buildCFG();
		void pin(Node* n, I32 b);
		BlockEnd walkBlock(I32 b);
		void setTerminator(I32 b, const BlockEnd& end);
		void computeRpo();
		void computeDominators();
		void computeLoops();
		void computeHoistBounds();
		void scheduleEarly(const List<Node*>& work, List<I32>& early);
		static Node* pendingInput(const Node* n, U32& next, const List<I32>& early);
		I32 deepestInput(const Node* n, const List<I32>& early) const;
		void scheduleLate(const List<Node*>& work, const List<I32>& early);
		static Node* pendingUser(const Node* n, U32& next, const List<U8>& done);
		I32 lateBlock(Node* n) const;
		void place(Node* n, I32 late, const List<I32>& early);
		void buildBlockLists();
		static B32 emitsEarly(const Node* n);

		static B32 isHeadNode(const Node* n);
		I32 ctrlBlock(Node* ctrl) const;

		I32 intersect(I32 a, I32 b) const;
		I32 lca(I32 a, I32 b) const;

		I32 useBlock(Node* u, Node* n) const;
		I32 hoistTarget(const Node* n, I32 late, I32 early) const;
		I32 homeBlock(Node* n) const { return ctrlBlock(n->getControlInput()); }
		B32 loadsGlobal(const Node* n) const;
		B32 isGuarded(const Node* n) const;

		struct LaterStores {
			void add(U32 store, const Addr& addr, U32 size);
			U32 firstClobber(const Addr& addr, U32 size) const;
		private:
			LoadCanonPass::LastOutside all;
			LoadCanonPass::LastOutside unrestricted; // stores that may alias a plain parameter
			U32 firstWild = 0;											 // the first store without an object
			Map<U32, LoadCanonPass::LastOutside> objects;
			// (group, 16-byte block) -> the first store to each byte
			std::map<Pair<U32, I64>, std::array<U32, LoadCanonPass::kVecBytes>> blocks;
		};

		enum class Visit : U8 {
			None,
			Entered, // what it waits for is on the stack
			Listed,
		};

		struct TopoScratch {
			List<I32> localOf; // node id -> local index in the current block (-1)
			List<I32> stHead;	 // memory-state node id -> local index of the store/call consuming it (-1)
			List<I32> stackTail;	// memory-state node id -> local index of its last save or alloc (-1)
			List<I32> touchedSt;	// state node ids to reset after the block
			List<I32> waitHead;		// per local index, the last extra edge into it (-1)
			List<I32> waitNext;		// edge -> next edge in the chain
			List<I32> waitFor;		// edge -> local index of its source
			List<Visit> visits;		// per local index
			List<I32> pending;		// stack of listInOrder
			List<Node*> out;			// topological order when some edge runs backward
			B32 backward = false; // some edge runs against local order
			List<I32> chain;			// writer local indices in memory order, each chain ends in -1
			List<I32> rank;				// per local index: position of the writer in chain (-1)
			List<Pair<I32, I32>> farLoads; // (first writer after the load's state, load), local indices
			I32 entry = -1;								 // the first writer that reads a state from another block
			List<I32> callPos;
			List<I32> calls; // memory order
			List<I32> need;
			List<Pair<I32, U32>> needStack;

			I32 local(const Node* n) const { return n ? localOf[n->getId()] : -1; }
			B32 writtenHere(const Node* m) const;
			void addEdge(Node* before, Node* after);
			void pushUnlisted(I32 i);
			void pushWaits(NodeSpan nodes, I32 i);
		};
		void topoOrder(Node** nodes, U32 k, const AliasAnalysis& aa, TopoScratch& scratch) const;
		static void listInOrder(NodeSpan nodes, TopoScratch& s);
		static void addAntiDeps(NodeSpan nodes, const AliasAnalysis& aa, TopoScratch& s);
		static void rankWriters(NodeSpan nodes, TopoScratch& s);
		static void addFarAntiDeps(NodeSpan nodes, const AliasAnalysis& aa, TopoScratch& s);
		static void addOrderEdges(NodeSpan nodes, TopoScratch& s);
		static void addStackEdges(NodeSpan nodes, TopoScratch& s);
		static B32 mayNotReturn(const Node* n);
		static void addTrapEdges(NodeSpan nodes, TopoScratch& s);
		static B32 numberCalls(NodeSpan nodes, TopoScratch& s);
		static I32 callsBefore(const Node* n, const TopoScratch& s);
		static I32 needOf(NodeSpan nodes, U32 i, TopoScratch& s);

		I32 fixedDataBlock(Node* n, const List<I32>& early) const;
		static Node* requireProj(Node* n, U32 index);
		static B32 isMemWriter(const Node* n);
	private:
		const Function& fn;
		List<Block> blocks;
		mutable List<I32> headIndex; // node id -> block, for heads and memoized control nodes (-1)
		List<I32> nodeBlock;				 // node id -> block, for placed nodes (-1 = unplaced)
		List<I32> post;							 // postorder number per block
		List<I32> rpoOrder;
		I32 entryBlock = -1;
		List<C8> guarded;			// filled by scheduleEarly
		List<Node*> floating; // function order
		List<Node*> pinned;		// stores, calls, asm and stack ops, placed by their control
		List<Node*> dataPhis; // data phis
		List<Node*> allocs;		// stack objects, function order
		// block b owns [start[b], start[b + 1])
		List<U32> predStart;
		List<U32> predFlat;
		List<U32> phiStart;
		List<Node*> phiFlat;
		List<U32> nodeStart;
		List<Node*> nodeFlat;
	};
} // namespace rat
