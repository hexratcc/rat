#include "analysis/alias_analysis.h"

#include "ir/node.h"
#include "ir/opcode.h"
#include "ir/type.h"

namespace rat {
	AliasAnalysis::AliasAnalysis(U32 pointerBytes, U64 restrictParams, U32 idBound)
	: ptrBytes(pointerBytes),
		addrs(restrictParams, idBound) {}

	U32 AliasAnalysis::getAccessSize(const Node* access) const {
		if(access->getOpcode() == Opcode::Load)
			return access->getType()->byteSize(ptrBytes);
		if(access->getOpcode() == Opcode::Store)
			return cast<StoreNode>(access)->getValue()->getType()->byteSize(ptrBytes);
		return 0;
	}

	B32 AliasAnalysis::isIdentified(const Node* n) {
		return n && (isa<AllocNode>(n) || isa<StackAllocNode>(n) || isa<GlobalNode>(n));
	}

	I32 AliasAnalysis::paramIndex(const Node* n) {
		const ProjNode* p = dyn_cast<ProjNode>(n);
		U32 first = StartNode::paramProjIndex(0);
		if(!p || !isa<StartNode>(p->getProducer()) || p->getIndex() < first)
			return -1;
		return (I32)(p->getIndex() - first);
	}

	B32 AliasAnalysis::isRestrictParam(I32 index, U64 restricts) {
		return index >= 0 && index < (I32)kMaxRestrictParams && (restricts >> index & 1);
	}

	B32 AliasAnalysis::mayCarryRestrict(List<const Node*> work, U64 restricts, U32 cap) {
		Set<const Node*> seen;
		while(!work.empty()) {
			const Node* c = work.back();
			work.pop_back();
			if(!c || !seen.insert(c).second)
				continue;
			if(seen.size() > cap)
				return true;
			Opcode op = c->getOpcode();
			I32 index = paramIndex(c);
			if(isRestrictParam(index, restricts))
				return true;
			B32 notDerived = op == Opcode::Constant || op == Opcode::Load || op == Opcode::Proj;
			if(index >= 0 || notDerived || isIdentified(c))
				continue;
			B32 merge = op == Opcode::Select || op == Opcode::Phi;
			if(!merge && !isArithmeticOpcode(op) && !isVectorUtilOpcode(op))
				return true;
			for(U32 i = 0; i < c->getInputCount(); ++i)
				if(const Node* in = c->getInput(i); in && in->getType() && in->getType()->isData())
					work.push_back(in);
		}
		return false;
	}

	U64 AliasAnalysis::restrictFacts(const Function& fn) {
		U64 restricts = fn.getAttrs().restrictParams;
		if(!restricts)
			return 0;
		List<const Node*> taken;
		for(Node* n : fn) {
			if(StoreNode* s = dyn_cast<StoreNode>(n); s && s->getInputCount())
				taken.push_back(s->getValue());
			else if(isa<CallNode>(n) || isa<AsmNode>(n))
				for(U32 i = 2; i < n->getInputCount(); ++i)
					taken.push_back(n->getInput(i));
		}
		return mayCarryRestrict(std::move(taken), restricts, ~0u) ? 0 : restricts;
	}

	AliasResult AliasAnalysis::alias(Node* addrA, U32 sizeA, Node* addrB, U32 sizeB) const {
		Addr a = addrs.get(addrA);
		Addr b = addrs.get(addrB);
		if(a.group == b.group && a.offset == b.offset)
			return AliasResult::MustAlias;
		if(sizeA && sizeB && disjoint(a, sizeA, b, sizeB))
			return AliasResult::NoAlias;
		return AliasResult::MayAlias;
	}
} // namespace rat
