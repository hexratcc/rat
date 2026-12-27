// a function owns its nodes and exposes two layers of API:
// - graph layer:    make() for raw node construction, iteration over all nodes, and
//                   maintenance helpers (ie. for passes)
// - builder layer:  blocks, jumps, and named variables, so a frontend can emit straight-line code
//                   statement by statement and get a valid graph with phis already placed
// emission always happens into the current insertion block (setInsertBlock). a block collects its
// predecessor control edges as other blocks jump to it and must be sealed once no further
// predecessors can appear.
#pragma once

#include "core.h"
#include "ir/debug_info.h"
#include "ir/node.h"
#include "ir/type.h"

namespace rat {
	struct Module;

	// symbol linkage, shared by functions and globals
	enum class Linkage {
		External,
		Internal
	};

	constexpr U32 kMaxRestrictParams = 64;

	struct FunctionAttrs {
		Linkage linkage = Linkage::External;
		U32 align = 0; // 0 = target default
		B32 variadic = false;
		B32 noInline = false;
		B32 callsSetjmp = false; // longjmp can run code after the call again
		U64 restrictParams = 0;
		CallAbi abi; // aggregate params and return

		B32 isInternal() const { return linkage == Linkage::Internal; }
	};

	struct Function {
		Function(Module& module, String name, const List<Type*>& params, Type* ret);

		Module& getModule() const;
		TypeContext& types() const;
		const String& getName() const { return name; }

		U32 getParamCount() const { return (U32)paramTypes.size(); }
		Type* getParamType(U32 index) const { return paramTypes[index]; }
		Type* getReturnType() const { return retType; }
		B32 returnsValue() const { return retType != nullptr; }

		const FunctionAttrs& getAttrs() const { return attrs; }
		FunctionAttrs& getAttrs() { return attrs; }

		// nodes created from here on carry loc
		void setLoc(U32 loc) { curLoc = loc; }
		DebugBody* getDebug() const { return debug.get(); }
		void setDebug(UniquePtr<DebugBody> d) { debug = std::move(d); }

		StartNode* getStart() const { return start; }
		StopNode* getStop() const { return stop; }

		// a node of op, see the node views for what imm holds
		Node* make(Opcode op, Type* type, NodeSpan inputs, I64 imm = 0);
		Node* make(Opcode op, Type* type, std::initializer_list<Node*> inputs, I64 imm = 0);

		using Var = U32;
		using Nodes = List<Node*>;

		// builder until seal() fixes the predecessor set
		struct Block {
			RegionNode* region = nullptr;
			List<Node*> preds;			 // incoming control edges
			List<Block*> predBlocks; // source block per pred (parallel)
			Node* ctrl = nullptr;		 // control anchor once active
			B32 sealed = false;
			B32 finished = false; // ended in a terminator
			// entered before any pred came in, a dead loop needs its trivial phis
			B32 entryless = false;
			List<Pair<Var, Node*>> defs;
			List<Pair<Var, PhiNode*>> incompletePhis;
		};

		// types
		Type* boolTy() const { return types().getBool(); }
		Type* ptrTy() const { return types().getPtr(); }
		Type* memTy() const { return types().getMemory(); }
		Type* ctrlTy() const { return types().getControl(); }
		Node* control() const { return cur->ctrl; }
		Node* param(U32 index);

		Node* constInt(Type* type, I64 value) { return make(Opcode::Constant, type, {}, value); }
		Node* constBool(B32 value) { return constInt(boolTy(), value ? 1 : 0); }
		Node* constFloat(Type* type, F64 value);

		// operations
		Node* binary(Opcode op, Node* lhs, Node* rhs) { return make(op, lhs->getType(), {lhs, rhs}); }
		Node* add(Node* lhs, Node* rhs) { return binary(Opcode::Add, lhs, rhs); }
		Node* sub(Node* lhs, Node* rhs) { return binary(Opcode::Sub, lhs, rhs); }
		Node* mul(Node* lhs, Node* rhs) { return binary(Opcode::Mul, lhs, rhs); }
		Node* and_(Node* lhs, Node* rhs) { return binary(Opcode::And, lhs, rhs); }
		Node* or_(Node* lhs, Node* rhs) { return binary(Opcode::Or, lhs, rhs); }
		Node* shl(Node* lhs, Node* rhs) { return binary(Opcode::Shl, lhs, rhs); }
		Node* lshr(Node* lhs, Node* rhs) { return binary(Opcode::LShr, lhs, rhs); }
		Node* ashr(Node* lhs, Node* rhs) { return binary(Opcode::AShr, lhs, rhs); }

		Node* unary(Opcode op, Node* in) { return make(op, in->getType(), {in}); }

		Node* compare(Opcode op, Node* lhs, Node* rhs) { return make(op, boolTy(), {lhs, rhs}); }
		Node* eq(Node* lhs, Node* rhs) { return compare(Opcode::Eq, lhs, rhs); }
		Node* ne(Node* lhs, Node* rhs) { return compare(Opcode::Ne, lhs, rhs); }

		Node* convert(Opcode op, Node* in, Type* to) { return make(op, to, {in}); }
		Node* zext(Node* in, Type* to) { return convert(Opcode::ZExt, in, to); }

		Node* load(Type* ty, Node* ptr, B32 isVolatile = false);
		void store(Node* pointer, Node* value, B32 isVolatile = false);

		Node* global(const String& name);
		Node* alloc(Type* type, U32 align = 0);

		Node* stackAlloc(Node* byteCount);
		Node* stackSave() { return make(Opcode::StackSave, ptrTy(), {control(), mem()}); }
		Node* stackRestore(Node* saved);

		// an indirect call has a target and an empty callee
		Node* call(const String& callee,
							 Type* retType,
							 const Nodes& args,
							 B32 varArgs = true,
							 const CallAbi& abi = {},
							 Node* target = nullptr);

		void inlineAsm(const String& text, const Nodes& args);

		// control
		ProjNode* proj(Node* tuple, U32 index, Type* type, const C8* label);
		PhiNode* phi(Type* type, RegionNode* region, const Nodes& values);

		// block api
		Block* createBlock(String name = "");

		// activate immediately so the body can be emitted before the back edge exists, and are sealed
		// after the latch is wired up
		Block* createLoopHeader(String name = "");
		void setInsertBlock(Block* block) {
			cur = block;
			if(block->region && block->preds.empty()) block->entryless = true;
		}
		B32 blockFinished() const { return cur && cur->finished; }

		// sealing activates the block, zero preds leaves it inactive (unreachable), one pred forwards
		// that control edge directly, two or more create a region node
		void seal(Block* block);
		void enterBlock(Block* block);
		void jmp(Block* target);
		void jumpif(Node* cond, Block* target);
		void switchJump(Node* selector, const List<Block*>& targets);

		// locals are declared with newVar (define later) or declareLocal (with an initializer),
		// then get and set them, SSA phi placement is handled for you
		Var newVar(String name, Type* type);
		Var declareLocal(String name, Node* init);
		Node* get(Var var) { return read(var, cur); }
		void set(Var var, Node* value);
		void bindVar(Var var, U32 inst);
		void bindDebug(U32 inst, Node* value);

		// terminators
		void ret(Node* value);

		List<Node*>::const_iterator begin() const { return nodes.begin(); }
		List<Node*>::const_iterator end() const { return nodes.end(); }
		U32 size() const { return (U32)nodes.size(); }
		U32 idBound() const { return nextId; }

		U64 getVersion() const { return version; }
		void touch() { ++version; }
		B32 isCleanFor(const void* pass) const;
		void markCleanFor(const void* pass);
		B32 hasReturn() const;

		List<U8> reachableControl() const; // by node id
		U32 dropUnreachablePreds(const List<U8>& reach);
		void eliminateDeadNodes(B32 includeControl = false);
		void pruneUnreachable();
		void removeNode(Node* n);

		friend struct Node;
	private:
		B32 isDeadNode(Node* n, B32 includeControl) const;
		void eraseMarked(const List<U8>& mark);

		// ssa construction
		Node* mem() { return get(memVar); }
		Node* read(Var var, Block* block);
		Node* readRecursive(Var var, Block* block);
		// tracks (block, var) slots holding a phi so trivial-phi removal patches
		// them without scanning every block
		void cacheDef(Block* block, Var var, Node* val);
		static Node** findDef(Block* block, Var var);
		void noteBinding(Var var, Node* value, Node* anchor, Node* after);
		Node* addPhiOperands(Var var, PhiNode* phi, Block* block);
		Node* tryRemoveTrivialPhi(PhiNode* phi);
		void replacePhiEverywhere(PhiNode* phi, Node* with);

		// blocks
		void addEdge(Node* exit, Block* to);

		// calls
		void bindEffects(Node* n);

		// signature
		Module* mod;
		String name;
		List<Type*> paramTypes;
		Type* retType; // null for a void function
		FunctionAttrs attrs;
		UniquePtr<DebugBody> debug;
		U32 curLoc = 0;

		// graph
		Arena arena;
		List<Node*> nodes; // in creation order
		U32 nextId = 0;
		StartNode* start = nullptr;
		StopNode* stop = nullptr;
		List<Node*> paramCache;

		// pass state
		U64 version = 0;					// bumped on every mutation
		U64 deadFreeAt = ~(U64)0; // version at the last dead-node sweep
		List<Pair<const void*, U64>> cleanAt;

		// builder state
		Block* cur = nullptr; // current insertion block
		List<Type*> varTypes;
		Var memVar = 0; // reserved variable carrying the memory token
		Map<PhiNode*, List<Pair<Block*, Var>>> phiDefSites;
		List<U32> varInst;					// var -> its debug var inst + 1
		Node* lastEffect = nullptr; // store or call last made, for debug bindings
	};
} // namespace rat
