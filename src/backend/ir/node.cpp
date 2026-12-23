#include "ir/node.h"

#include "ir/function.h"

namespace rat {
	Node::Node(Function& fn, Opcode op, Type* type, NodeSpan inputs, I64 imm)
	: op(op),
		ty(type),
		fn(&fn),
		loc(fn.curLoc),
		imm(imm) {
		fn.touch();
		id = fn.nextId++;
		inputCount = inputs.size();
		if(inputCount) {
			inputCap = inputCount;
			this->inputs = fn.arena.makeArray<Node*>(inputCap);
			inputPos = fn.arena.makeArray<U32>(inputCap);
			std::memcpy(this->inputs, inputs.begin(), sizeof(Node*) * inputCount);
			for(U32 i = 0; i < inputCount; ++i)
				if(Node* in = this->inputs[i]) in->addUser(this, i);
		}
	}

	void Node::addUser(Node* user, U32 slot) {
		if(userCount == userCap) {
			U32 cap = userCap ? userCap * 2 : 4;
			Node** grown = fn->arena.makeArray<Node*>(cap);
			U32* grownSlots = fn->arena.makeArray<U32>(cap);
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
		if(needed <= inputCap) return;
		U32 cap = std::max(inputCap ? inputCap * 2 : 4, needed);
		Node** grown = fn->arena.makeArray<Node*>(cap);
		U32* grownPos = fn->arena.makeArray<U32>(cap);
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
		if(value) value->addUser(this, inputCount - 1);
	}

	void Node::detachInput(U32 index) {
		Node* def = inputs[index];
		U32 at = inputPos[index];
		U32 last = --def->userCount;
		if(at == last) return;
		Node* moved = def->users[last];
		U32 slot = def->userSlots[last];
		def->users[at] = moved;
		def->userSlots[at] = slot;
		moved->inputPos[slot] = at;
	}

	void Node::setInput(U32 index, Node* value) {
		assert(index < inputCount && "setInput on a slot that is not live");
		Node* old = inputs[index];
		if(old == value) return;
		fn->touch();
		if(old) detachInput(index);
		inputs[index] = value;
		if(value) value->addUser(this, index);
	}

	void Node::removeInput(U32 index) {
		assert(index < inputCount && "removeInput on a slot that is not live");
		fn->touch();
		if(inputs[index]) detachInput(index);
		for(U32 i = index + 1; i < inputCount; ++i) {
			inputs[i - 1] = inputs[i];
			inputPos[i - 1] = inputPos[i];
			if(inputs[i - 1]) inputs[i - 1]->userSlots[inputPos[i - 1]] = i - 1;
		}
		--inputCount;
	}

	void Node::clearInputs() {
		if(inputCount) fn->touch();
		for(U32 i = 0; i < inputCount; ++i)
			if(inputs[i]) detachInput(i);
		inputCount = 0;
	}

	void Node::replaceAllUsesWith(Node* value) {
		if(value == this) return;
		if(DebugBody* dbg = fn->getDebug()) dbg->retarget(this, value);
		if(userCount) fn->touch();
		for(U32 u = 0; u < userCount; ++u) {
			Node* user = users[u];
			for(U32 i = 0, e = user->inputCount; i < e; ++i)
				if(user->inputs[i] == this) {
					user->inputs[i] = value;
					if(value) value->addUser(user, i);
				}
		}
		userCount = 0;
	}

	B32 Node::inputEdgeIndexed(U32 index) const {
		const Node* in = inputs[index];
		U32 at = inputPos[index];
		return at < in->userCount && in->users[at] == this && in->userSlots[at] == index;
	}

	Node* Node::getControlInput() const {
		// for Phi, input[0] is the controlling Region
		I32 slot = getOpcodeInfo(op).controlInputIndex;
		if(slot < 0 || (U32)slot >= getInputCount()) return nullptr;
		return getInput((U32)slot);
	}

	ProjNode* Node::projection(U32 index) const {
		for(U32 i = 0; i < userCount; ++i)
			if(ProjNode* p = dyn_cast<ProjNode>(users[i]))
				if(p->getIndex() == index) return p;
		return nullptr;
	}

	void Node::setLabel(const C8* l) { label = fn->arena.internString(l, l ? std::strlen(l) : 0); }

	NodeText& Node::textPayload() {
		if(!text) text = fn->arena.make<NodeText>();
		return *text;
	}

	Node* Node::cloneShell(Function& into) const {
		if(op == Opcode::Start || op == Opcode::Stop || op == Opcode::Return) return nullptr;
		List<Node*> nulls(inputCount, nullptr);
		Node* clone = into.make(op, ty, nulls, imm);
		clone->flags = flags;
		if(op == Opcode::Proj)
			clone->setLabel(label);
		else if(op == Opcode::Alloc)
			clone->allocType = allocType;
		else if(op == Opcode::Call || op == Opcode::Global || op == Opcode::Asm)
			clone->textPayload() = *text;
		return clone;
	}

	void RegionNode::removePredecessor(U32 index) {
		for(PhiNode* p : usersOfType<PhiNode>(this)) p->removeInput(1 + index);
		removeInput(index);
	}

	RegionNode* PhiNode::getRegion() const { return cast<RegionNode>(getInput(0)); }

	std::optional<ByvalArg> CallAbi::byvalAt(U32 index) const {
		return index < byval.size() ? byval[index] : std::nullopt;
	}

	B32 isControlNode(const Node* n) {
		return n->isCFG() || (isa<ProjNode>(n) && n->getType()->isControl());
	}

	Node* memoryInput(const Node* n) {
		B32 access = isa<LoadNode>(n) || isa<StoreNode>(n) || isa<CallNode>(n) || isa<AsmNode>(n);
		if(access || isStackOpcode(n->getOpcode())) return n->getInput(1);
		return nullptr;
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
			if(user->getInput(i) == def) return true;
		return false;
	}

} // namespace rat
