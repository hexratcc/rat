// a function body is a single graph of nodes, control flow, memory state, and data values are all
// just typed edges between nodes:
// - data:    ordinary values (int/float/ptr), free to float anywhere the schedule allows, order is
//            implied purely by dependencies
// - control: a token that threads through Start -> if/region/... -> return, nodes that must execute
//            at a particular point (load, store, call, terminators) take it as an input
// - memory:  the heap as an SSA value, store consumes one memory state and produces the next, load
//            consumes, so independent memory chains can reorder freely while dependent ones can't
// nodes that produce several results at once (start, if, call) have a tuple type, consumers reach
// individual elements through projection nodes. ie. an if yields two control projections
// (then/else), a call yields control, memory, and optionally a value.
// every node is a plain Node, the subclasses below are data-less typed views over it

#ifndef RAT_IR_NODE_H
#define RAT_IR_NODE_H

#include "core.h"
#include "ir/opcode.h"
#include "ir/type.h"

#include <optional>

namespace rat {
	struct Function;
	struct ProjNode;
	struct Node;

	struct NodeSpan {
		NodeSpan() = default;
		NodeSpan(Node* const* ptr, U32 count)
		: ptr(ptr),
			count(count) {}
		NodeSpan(const List<Node*>& list)
		: ptr(list.data()),
			count((U32)list.size()) {}

		Node* const* begin() const { return ptr; }
		Node* const* end() const { return ptr + count; }
		U32 size() const { return count; }
		B32 empty() const { return count == 0; }
		Node* operator[](U32 i) const { return ptr[i]; }

		Node* const* ptr = nullptr;
		U32 count = 0;
	};

	enum class NodeFlag : U8 {
		Nsw = 1u << 0,
		Volatile = 1u << 1,
		LoopHeader = 1u << 2,
		Indirect = 1u << 3,
		FixedArgs = 1u << 4, // a call whose callee is not variadic
	};

	enum class AbiClass : U8 {
		None,
		Integer,
		Sse,
		Memory,
		X87
	};

	struct AbiRegs {
		U8 count = 0;
		AbiClass cls[2] = {};

		U32 countOf(AbiClass c) const { return (U32)std::count(cls, cls + count, c); }
	};

	struct ByvalArg {
		U32 bytes = 0;
		U32 align = 0;
	};

	struct CallAbi {
		List<std::optional<ByvalArg>> byval;
		List<B32> zeroExt; // unsigned narrow int args, the caller widens them to 32 bits
		AbiRegs ret;

		std::optional<ByvalArg> byvalAt(U32 index) const;
		B32 zeroExtAt(U32 index) const { return index < zeroExt.size() && zeroExt[index]; }
	};

	// Call callee, Global symbol or Asm template, and the call abi
	struct NodeText {
		String text;
		CallAbi abi;
	};

	struct Node {
		Node(Function& fn, Opcode op, Type* type, NodeSpan inputs, I64 imm);

		Node(const Node&) = delete;
		Node& operator=(const Node&) = delete;

		Opcode getOpcode() const { return op; }
		const C8* getMnemonic() const { return getOpcodeInfo(op).mnemonic; }
		Type* getType() const { return ty; }
		U32 getId() const { return id; }

		// index into the function's DebugBody locs, 0 = none
		U32 getLoc() const { return loc; }
		void setLoc(U32 l) { loc = l; }

		U32 getInputCount() const { return inputCount; }
		Node* getInput(U32 index) const { return inputs[index]; }

		NodeSpan getUsers() const { return NodeSpan{users, userCount}; }
		U32 getUserSlot(U32 index) const { return userSlots[index]; }
		B32 hasUsers() const { return userCount != 0; }

		// all edge mutation keeps the users index consistent
		void addInput(Node* value);
		void setInput(U32 index, Node* value);
		void removeInput(U32 index);
		void clearInputs();

		// rewrite every user's matching operand to point at value instead, this node keeps its own
		// inputs and typically becomes dead afterwards
		void replaceAllUsesWith(Node* value);

		B32 isCFG() const { return getOpcodeInfo(op).isCFG; }
		B32 hasSideEffects() const { return getOpcodeInfo(op).hasSideEffects; }
		B32 isCommutative() const { return getOpcodeInfo(op).isCommutative; }

		// the users entry of input index points back at this node and slot
		B32 inputEdgeIndexed(U32 index) const;

		// the control anchor for anchored nodes
		Node* getControlInput() const;

		// find this node's projection or null
		ProjNode* projection(U32 index) const;

		// payload, see the views for what imm holds
		I64 getImm() const { return imm; }
		B32 hasFlag(NodeFlag flag) const { return flags & (U8)flag; }
		void setFlag(NodeFlag flag, B32 on) { flags = on ? flags | (U8)flag : flags & ~(U8)flag; }
		void setLabel(const C8* label);
		void setAllocType(Type* type) { allocType = type; }
		void setText(const String& s) { textPayload().text = s; }
		// same kind and payload in into with null inputs, null for Start, Stop and Return
		Node* cloneShell(Function& into) const;
	protected:
		void detachInput(U32 index); // drop the users entry of a live slot
		void addUser(Node* user, U32 slot);
		void growInputs(U32 needed);
		NodeText& textPayload();

		Opcode op;
		U32 id; // unique per function
		Type* ty;
		Function* fn;
		Node** inputs = nullptr;	// ordered defs, may hold null placeholders
		Node** users = nullptr;		// reverse edges, one entry per using operand
		U32* inputPos = nullptr;	// index of this node's entry in inputs[i]->users
		U32* userSlots = nullptr; // slot of users[k] that points here
		U32 inputCount = 0;
		U32 inputCap = 0;
		U32 userCount = 0;
		U32 userCap = 0;
		U32 loc = 0;
		U8 flags = 0;
		I64 imm;
		union {
			NodeText* text = nullptr; // Call, Global, Asm
			const C8* label;					// Proj
			Type* allocType;					// Alloc
		};
	};

	// input 0 is the control anchor, input 1 the memory state read
	struct AnchoredNode : Node {
		Node* getControl() const { return getInput(0); }
		Node* getMemory() const { return getInput(1); }
	};

	// a view with one opcode, isa<T> asks T::hasOpcode
	template <Opcode Op, typename Base = Node> struct FixedOpcodeNode : Base {
		static B32 hasOpcode(Opcode op) { return op == Op; }
	};

	// function entry
	struct StartNode : FixedOpcodeNode<Opcode::Start> {
		// tuple producer whose projections are the entry control token, the initial memory state, and
		// one projection per parameter
		static constexpr U32 controlProjIndex() { return 0; }
		static constexpr U32 memoryProjIndex() { return 1; }
		static constexpr U32 paramProjIndex(U32 index) { return 2 + index; }
	};

	// function exit
	struct StopNode : FixedOpcodeNode<Opcode::Stop> {};

	struct ReturnNode : FixedOpcodeNode<Opcode::Return, AnchoredNode> {
		B32 hasValue() const { return getInputCount() > 2; }
		Node* getValue() const { return hasValue() ? getInput(2) : nullptr; }
	};

	// control merge point, one input per predecessor control edge
	// the only place data flow can merge too, each PhiNode names its Region and carries one value per
	// Region predecessor
	struct RegionNode : FixedOpcodeNode<Opcode::Region> {
		U32 getPredecessorCount() const { return getInputCount(); }
		Node* getPredecessor(U32 index) const { return getInput(index); }

		B32 isLoopHeader() const { return hasFlag(NodeFlag::LoopHeader); }
	};

	struct IfNode : FixedOpcodeNode<Opcode::If> {
		Node* getControl() const { return getInput(0); }
		Node* getPredicate() const { return getInput(1); }
		static constexpr U32 thenProjIndex() { return 0; }
		static constexpr U32 elseProjIndex() { return 1; }
	};

	// multi-way branch on a dense selector, proj i is the slot i control edge
	struct SwitchNode : FixedOpcodeNode<Opcode::Switch> {
		Node* getControl() const { return getInput(0); }
		Node* getSelector() const { return getInput(1); }
		U32 getSlotCount() const { return getType()->getTupleElementCount(); }
	};

	// selects element imm from a tuple producer (Start, If, Call, Switch)
	struct ProjNode : FixedOpcodeNode<Opcode::Proj> {
		Node* getProducer() const { return getInput(0); }
		U32 getIndex() const { return (U32)imm; }
		const C8* getLabel() const { return label; }
	};

	// SSA merge, memory phis merge memory states the same way data phis merge values
	// inputs[0] = owning Region
	// inputs[1 ... n] = incoming values
	struct PhiNode : FixedOpcodeNode<Opcode::Phi> {
		RegionNode* getRegion() const;
		U32 getValueCount() const { return getInputCount() - 1; }
		Node* getValue(U32 index) const { return getInput(1 + index); }
	};

	// integer or floating constant, imm holds the bits
	struct ConstantNode : FixedOpcodeNode<Opcode::Constant> {
		I64 getValue() const { return imm; }
	};

	struct BinaryNode : Node {
		static B32 hasOpcode(Opcode op) { return isBinaryOpcode(op); }

		Node* getLHS() const { return getInput(0); }
		Node* getRHS() const { return getInput(1); }

		B32 isNsw() const { return hasFlag(NodeFlag::Nsw); }
	};

	struct UnaryNode : Node {
		static B32 hasOpcode(Opcode op) { return isUnaryOpcode(op); }

		Node* getOperand() const { return getInput(0); }
	};

	struct CompareNode : Node {
		static B32 hasOpcode(Opcode op) { return isCompareOpcode(op); }

		Node* getLHS() const { return getInput(0); }
		Node* getRHS() const { return getInput(1); }
	};

	struct ConvertNode : Node {
		static B32 hasOpcode(Opcode op) { return isConvertOpcode(op); }

		Node* getOperand() const { return getInput(0); }
	};

	// consumes a memory state but does not produce one, so loads on the same state may reorder
	// freely, the control anchor gives the schedule a latest legal position
	struct LoadNode : FixedOpcodeNode<Opcode::Load, AnchoredNode> {
		Node* getPointer() const { return getInput(2); }

		// a volatile access is never removed, merged, forwarded or widened
		B32 isVolatile() const { return hasFlag(NodeFlag::Volatile); }
	};

	// produces the next memory state
	struct StoreNode : FixedOpcodeNode<Opcode::Store, AnchoredNode> {
		Node* getPointer() const { return getInput(2); }
		Node* getValue() const { return getInput(3); }

		B32 isVolatile() const { return hasFlag(NodeFlag::Volatile); }
	};

	// control, memory, [target if indirect,] args..
	struct CallNode : FixedOpcodeNode<Opcode::Call, AnchoredNode> {
		const String& getCallee() const { return text->text; }
		U32 getArgCount() const { return getInputCount() - 2 - (isIndirect() ? 1 : 0); }
		Node* getArg(U32 index) const { return getInput(2 + (isIndirect() ? 1 : 0) + index); }
		B32 returnsValue() const { return getType()->getTupleElementCount() == 3; }
		B32 isIndirect() const { return hasFlag(NodeFlag::Indirect); }
		Node* getTarget() const { return isIndirect() ? getInput(2) : nullptr; }

		// whether the callee may be variadic
		B32 isVarArgs() const { return !hasFlag(NodeFlag::FixedArgs); }

		const CallAbi& getAbi() const { return text->abi; }
		void setAbi(CallAbi a) { textPayload().abi = std::move(a); }

		// post-call
		static constexpr U32 controlProjIndex() { return 0; }
		static constexpr U32 memoryProjIndex() { return 1; }
		static constexpr U32 valueProjIndex() { return 2; }
	};

	// inline assembly, control, memory, input operand values.., imm is the output count
	struct AsmNode : FixedOpcodeNode<Opcode::Asm, AnchoredNode> {
		const String& getText() const { return text->text; }
		Node* getInputOperand(U32 index) const { return getInput(2 + index); }
		U32 getOutputCount() const { return (U32)imm; }

		static constexpr U32 controlProjIndex() { return 0; }
		static constexpr U32 memoryProjIndex() { return 1; }
		static constexpr U32 outputProjIndex(U32 index) { return 2 + index; }
	};

	// broadcast one scalar into every lane of a vector
	struct SplatNode : FixedOpcodeNode<Opcode::Splat> {
		Node* getScalar() const { return getInput(0); }
	};

	// read lane imm of a vector as a scalar
	struct ExtractNode : FixedOpcodeNode<Opcode::Extract> {
		Node* getVector() const { return getInput(0); }
		U32 getLane() const { return (U32)imm; }
	};

	// build a vector from one scalar per lane
	struct PackNode : FixedOpcodeNode<Opcode::Pack> {
		U32 getLaneCount() const { return getInputCount(); }
		Node* getLane(U32 index) const { return getInput(index); }
	};

	// branch-free choice between two already-computed values
	struct SelectNode : FixedOpcodeNode<Opcode::Select> {
		Node* getCondition() const { return getInput(0); }
		Node* getTrue() const { return getInput(1); }
		Node* getFalse() const { return getInput(2); }
	};

	// lane i of the result is lane (sel >> 4i) & 15 of the lanes of first followed by those of second,
	// imm is sel
	struct ShuffleNode : FixedOpcodeNode<Opcode::Shuffle> {
		static constexpr U32 kSourceBits = 4;
		static constexpr U32 kSourceMask = (1u << kSourceBits) - 1;
		static constexpr U32 kMaxLanes = 4; // a 16-bit selector holds four sources

		Node* getFirst() const { return getInput(0); }
		Node* getSecond() const { return getInput(1); }
		U16 getSelector() const { return (U16)imm; }
		U32 getSource(U32 lane) const { return imm >> (kSourceBits * lane) & kSourceMask; }
	};

	// address of a module-level symbol (global or function), as a pointer
	struct GlobalNode : FixedOpcodeNode<Opcode::Global> {
		const String& getSymbol() const { return text->text; }
	};

	// fixed-size frame slot yielding a pointer, imm is the align
	struct AllocNode : FixedOpcodeNode<Opcode::Alloc> {
		Type* getAllocType() const { return allocType; }
		U32 getAlign() const { return (U32)imm; }
	};

	// run-time stack bump
	struct StackAllocNode : FixedOpcodeNode<Opcode::StackAlloc, AnchoredNode> {
		Node* getSize() const { return getInput(2); }
	};

	// puts a saved stack top back and produces the next memory state
	struct StackRestoreNode : FixedOpcodeNode<Opcode::StackRestore, AnchoredNode> {
		Node* getSaved() const { return getInput(2); }
	};

	// clang-format off
	// isa/dyn_cast are null-safe
	// cast is an unchecked static_cast and must only be used when the opcode is already known
	template <typename T> B32 isa(const Node* n) { static_assert(sizeof(T) == sizeof(Node), "views hold no data"); return n && T::hasOpcode(n->getOpcode()); }
	template <typename T> T* cast(Node* n) { static_assert(sizeof(T) == sizeof(Node), "views hold no data"); return static_cast<T*>(n); }
	template <typename T> const T* cast(const Node* n) { static_assert(sizeof(T) == sizeof(Node), "views hold no data"); return static_cast<const T*>(n); }
	template <typename T> T* dyn_cast(Node* n) { return isa<T>(n) ? static_cast<T*>(n) : nullptr; }
	template <typename T> const T* dyn_cast(const Node* n) { return isa<T>(n) ? static_cast<const T*>(n) : nullptr; }
	// clang-format on

	template <typename T> List<T*> usersOfType(const Node* n) {
		List<T*> out;
		for(Node* u : n->getUsers())
			if(T* t = dyn_cast<T>(u))
				out.push_back(t);
		return out;
	}

	B32 isControlNode(const Node* n);
	// the state a load, store, call, asm or stack op reads, else null
	Node* memoryInput(const Node* n);
	// the arms are the two operands of compare in either order, then a select of them is a min or max
	B32 armsAreOperands(const Node* compare, const Node* trueValue, const Node* falseValue);
	// a select of the smaller or larger operand of an f32 or f64 flt or fgt, one minss or maxss
	B32 floatMinMax(const Type* type,
									const Node* compare,
									const Node* trueValue,
									const Node* falseValue);
	// the select picks the lhs of its compare when the compare holds
	B32 picksCompareLhs(const Node* select);
	// user lists def among its inputs
	B32 listsAsInput(const Node* user, const Node* def);
} // namespace rat

#endif
