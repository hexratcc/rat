#include "ir/node.h"

#include "ir/function.h"

namespace rat {
	Node::Node(Function& fn, Opcode op, Type* type, NodeSpan inputs, I64 imm)
	: op(op),
		ty(type),
		fn(&fn),
		loc(fn.curLoc),
		imm(imm) {
		id = fn.allocateId();
		inputCount = inputs.size();
		if(inputCount) {
			inputCap = inputCount;
			this->inputs = fn.allocEdges(inputCap);
			inputPos = fn.allocSlots(inputCap);
			std::memcpy(this->inputs, inputs.begin(), sizeof(Node*) * inputCount);
			for(U32 i = 0; i < inputCount; ++i)
				if(Node* in = this->inputs[i])
					in->addUser(this, i);
		}
	}

	const C8* Node::getMnemonic() const { return getOpcodeMnemonic(op); }

	void Node::addUser(Node* user, U32 slot) {
		if(userCount == userCap) {
			U32 cap = userCap ? userCap * 2 : 4;
			Node** grown = fn->allocEdges(cap);
			U32* grownSlots = fn->allocSlots(cap);
			if(userCount) {
				std::memcpy(grown, users, sizeof(Node*) * userCount);
				std::memcpy(grownSlots, userSlots, sizeof(U32) * userCount);
			}
			users = grown;
			userSlots = grownSlots;
			userCap = cap;
		}
		user->inputPos[slot] = userCount;
		userSlots[userCount] = slot;
		users[userCount++] = user;
	}

	void Node::growInputs(U32 needed) {
		if(needed <= inputCap)
			return;
		U32 cap = std::max(inputCap ? inputCap * 2 : 4, needed);
		Node** grown = fn->allocEdges(cap);
		U32* grownPos = fn->allocSlots(cap);
		if(inputCount) {
			std::memcpy(grown, inputs, sizeof(Node*) * inputCount);
			std::memcpy(grownPos, inputPos, sizeof(U32) * inputCount);
		}
		inputs = grown;
		inputPos = grownPos;
		inputCap = cap;
	}

	void Node::addInput(Node* value) {
		fn->touch();
		growInputs(inputCount + 1);
		inputs[inputCount++] = value;
		if(value)
			value->addUser(this, inputCount - 1);
	}

	void Node::detachInput(U32 index) {
		Node* def = inputs[index];
		U32 at = inputPos[index];
		U32 last = --def->userCount;
		if(at == last)
			return;
		Node* moved = def->users[last];
		U32 slot = def->userSlots[last];
		def->users[at] = moved;
		def->userSlots[at] = slot;
		moved->inputPos[slot] = at;
	}

	void Node::setInput(U32 index, Node* value) {
		assert(index < inputCount && "setInput on a slot that is not live");
		Node* old = inputs[index];
		if(old == value)
			return;
		fn->touch();
		if(old)
			detachInput(index);
		inputs[index] = value;
		if(value)
			value->addUser(this, index);
	}

	void Node::removeInput(U32 index) {
		assert(index < inputCount && "removeInput on a slot that is not live");
		fn->touch();
		if(inputs[index])
			detachInput(index);
		for(U32 i = index + 1; i < inputCount; ++i) {
			inputs[i - 1] = inputs[i];
			inputPos[i - 1] = inputPos[i];
			if(inputs[i - 1])
				inputs[i - 1]->userSlots[inputPos[i - 1]] = i - 1;
		}
		--inputCount;
	}

	void Node::clearInputs() {
		if(inputCount)
			fn->touch();
		for(U32 i = 0; i < inputCount; ++i)
			if(inputs[i])
				detachInput(i);
		inputCount = 0;
	}

	void Node::replaceAllUsesWith(Node* value) {
		if(value == this)
			return;
		if(DebugBody* dbg = fn->getDebug())
			dbg->retarget(this, value);
		if(userCount)
			fn->touch();
		for(U32 u = 0; u < userCount; ++u) {
			Node* user = users[u];
			for(U32 i = 0, e = user->inputCount; i < e; ++i)
				if(user->inputs[i] == this) {
					user->inputs[i] = value;
					if(value)
						value->addUser(user, i);
				}
		}
		userCount = 0;
	}

	B32 Node::inputEdgeIndexed(U32 index) const {
		const Node* in = inputs[index];
		U32 at = inputPos[index];
		return at < in->userCount && in->users[at] == this && in->userSlots[at] == index;
	}

	B32 Node::isCFG() const { return getOpcodeInfo(op).isCFG; }

	B32 Node::hasSideEffects() const { return getOpcodeInfo(op).hasSideEffects; }

	B32 Node::isCommutative() const { return getOpcodeInfo(op).isCommutative; }

	Node* Node::getControlInput() const {
		// for Phi, input[0] is the controlling Region
		I32 slot = getOpcodeInfo(op).controlInputIndex;
		if(slot < 0 || (U32)slot >= getInputCount())
			return nullptr;
		return getInput((U32)slot);
	}

	ProjNode* Node::projection(U32 index) const {
		for(U32 i = 0; i < userCount; ++i)
			if(ProjNode* p = dyn_cast<ProjNode>(users[i]))
				if(p->getIndex() == index)
					return p;
		return nullptr;
	}

	void Node::setFlag(NodeFlag flag, B32 on) {
		if(on)
			flags |= (U8)flag;
		else
			flags &= (U8) ~(U8)flag;
	}

	void Node::setLabel(const C8* l) { label = fn->internString(l, l ? std::strlen(l) : 0); }

	void Node::setAllocType(Type* type) { allocType = type; }

	NodeText& Node::textPayload() {
		if(!text)
			text = fn->arena.make<NodeText>();
		return *text;
	}

	void Node::setText(const String& s) { textPayload().text = s; }

	void Node::copyPayload(const Node& n) {
		flags = n.flags;
		if(op == Opcode::Proj)
			setLabel(n.label);
		else if(op == Opcode::Alloc)
			allocType = n.allocType;
		else if(op == Opcode::Call || op == Opcode::Global || op == Opcode::Asm)
			textPayload() = *n.text;
	}

	Node* AnchoredNode::getControl() const { return getInput(0); }
	Node* AnchoredNode::getMemory() const { return getInput(1); }

	B32 ReturnNode::hasValue() const { return getInputCount() > 2; }
	Node* ReturnNode::getValue() const { return hasValue() ? getInput(2) : nullptr; }

	U32 RegionNode::getPredecessorCount() const { return getInputCount(); }
	Node* RegionNode::getPredecessor(U32 index) const { return getInput(index); }
	B32 RegionNode::isLoopHeader() const { return hasFlag(NodeFlag::LoopHeader); }

	Node* IfNode::getControl() const { return getInput(0); }
	Node* IfNode::getPredicate() const { return getInput(1); }

	Node* SwitchNode::getControl() const { return getInput(0); }
	Node* SwitchNode::getSelector() const { return getInput(1); }
	U32 SwitchNode::getSlotCount() const { return getType()->getTupleElementCount(); }

	Node* ProjNode::getProducer() const { return getInput(0); }
	U32 ProjNode::getIndex() const { return (U32)imm; }
	const C8* ProjNode::getLabel() const { return label; }

	RegionNode* PhiNode::getRegion() const { return cast<RegionNode>(getInput(0)); }
	U32 PhiNode::getValueCount() const { return getInputCount() - 1; }
	Node* PhiNode::getValue(U32 index) const { return getInput(1 + index); }

	I64 ConstantNode::getValue() const { return imm; }

	Node* BinaryNode::getLHS() const { return getInput(0); }
	Node* BinaryNode::getRHS() const { return getInput(1); }

	Node* UnaryNode::getOperand() const { return getInput(0); }

	Node* CompareNode::getLHS() const { return getInput(0); }
	Node* CompareNode::getRHS() const { return getInput(1); }

	Node* ConvertNode::getOperand() const { return getInput(0); }

	Node* LoadNode::getPointer() const { return getInput(2); }

	Node* StoreNode::getPointer() const { return getInput(2); }
	Node* StoreNode::getValue() const { return getInput(3); }

	U32 AbiRegs::countOf(AbiClass c) const { return (U32)std::count(cls, cls + count, c); }

	std::optional<ByvalArg> CallAbi::byvalAt(U32 index) const {
		return index < byval.size() ? byval[index] : std::nullopt;
	}

	B32 CallAbi::zeroExtAt(U32 index) const { return index < zeroExt.size() && zeroExt[index]; }

	const String& CallNode::getCallee() const { return text->text; }
	// indirect calls reserve one extra input (index 2) for the target pointer
	U32 CallNode::getArgCount() const { return getInputCount() - 2 - (isIndirect() ? 1 : 0); }
	Node* CallNode::getArg(U32 index) const { return getInput(2 + (isIndirect() ? 1 : 0) + index); }
	B32 CallNode::returnsValue() const { return getType()->getTupleElementCount() == 3; }
	B32 CallNode::isIndirect() const { return hasFlag(NodeFlag::Indirect); }
	Node* CallNode::getTarget() const { return isIndirect() ? getInput(2) : nullptr; }
	const CallAbi& CallNode::getAbi() const { return text->abi; }
	void CallNode::setAbi(CallAbi a) { textPayload().abi = std::move(a); }

	const String& AsmNode::getText() const { return text->text; }
	Node* AsmNode::getInputOperand(U32 index) const { return getInput(2 + index); }

	const String& GlobalNode::getSymbol() const { return text->text; }

	Type* AllocNode::getAllocType() const { return allocType; }
	U32 AllocNode::getAlign() const { return (U32)imm; }

	Node* StackAllocNode::getSize() const { return getInput(2); }

	Node* StackRestoreNode::getSaved() const { return getInput(2); }

	Node* SplatNode::getScalar() const { return getInput(0); }

	Node* ExtractNode::getVector() const { return getInput(0); }
	U32 ExtractNode::getLane() const { return (U32)imm; }

	U32 PackNode::getLaneCount() const { return getInputCount(); }
	Node* PackNode::getLane(U32 index) const { return getInput(index); }

	Node* SelectNode::getCondition() const { return getInput(0); }
	Node* SelectNode::getTrue() const { return getInput(1); }
	Node* SelectNode::getFalse() const { return getInput(2); }

	Node* ShuffleNode::getFirst() const { return getInput(0); }
	Node* ShuffleNode::getSecond() const { return getInput(1); }
	U16 ShuffleNode::getSelector() const { return (U16)imm; }
	U32 ShuffleNode::getSource(U32 lane) const { return imm >> (kSourceBits * lane) & kSourceMask; }

	B32 isControlNode(const Node* n) {
		return n->isCFG() || (isa<ProjNode>(n) && n->getType()->isControl());
	}

	Node* memoryInput(const Node* n) {
		B32 access = isa<LoadNode>(n) || isa<StoreNode>(n) || isa<CallNode>(n) || isa<AsmNode>(n);
		if(access || isStackOpcode(n->getOpcode()))
			return n->getInput(1);
		return nullptr;
	}

	Node* cloneShell(Function& into, const Node* n) {
		if(isa<StartNode>(n) || isa<StopNode>(n) || isa<ReturnNode>(n))
			return nullptr;
		List<Node*> nulls(n->getInputCount(), nullptr);
		Node* clone = into.make(n->getOpcode(), n->getType(), nulls, n->getImm());
		clone->copyPayload(*n);
		if(CallNode* call = dyn_cast<CallNode>(clone))
			call->setVarArgs(true); // the variadic bit is not carried over
		return clone;
	}

	Node* createArith(Function& fn, Opcode op, Type* type, Node* const* inputs) {
		if(!isArithmeticOpcode(op) && op != Opcode::Select)
			return nullptr;
		return fn.make(op, type, NodeSpan(inputs, getOpcodeInfo(op).minInputs));
	}

	B32 armsAreOperands(const Node* compare, const Node* trueValue, const Node* falseValue) {
		const Node* l = compare->getInput(0);
		const Node* r = compare->getInput(1);
		return (trueValue == l && falseValue == r) || (trueValue == r && falseValue == l);
	}

	B32 floatMinMax(const Type* type,
									const Node* compare,
									const Node* trueValue,
									const Node* falseValue) {
		B32 orders = isFloatOrderOpcode(compare->getOpcode());
		B32 sse = type->isFloat() && type->getFloatWidth() <= 64;
		return sse && orders && armsAreOperands(compare, trueValue, falseValue);
	}

	B32 picksCompareLhs(const Node* select) {
		return select->getInput(1) == select->getInput(0)->getInput(0);
	}

	B32 listsAsInput(const Node* user, const Node* def) {
		for(U32 i = 0, e = user->getInputCount(); i < e; ++i)
			if(user->getInput(i) == def)
				return true;
		return false;
	}

} // namespace rat
