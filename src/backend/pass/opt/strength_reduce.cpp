#include "pass/opt/strength_reduce.h"

#include "ir/function.h"
#include "ir/node.h"
#include "pass/opt/fold.h"

namespace rat {
	namespace detail {
		B32 matchLinearIV(PhiNode* p, I64& step, U32& recIdx) {
			if(!p->getType()->isInt() || p->getValueCount() != 2)
				return false;
			for(U32 i = 0; i < 2; ++i)
				if(ConstantNode* c = offsetOf(p->getValue(i), p)) {
					step = c->getValue();
					recIdx = i;
					return true;
				}
			return false;
		}

		// p < c or p <= c for a constant c, whose then arm is the back edge of p
		CompareNode* loopTest(PhiNode* p, U32 recIdx) {
			ProjNode* thenP = dyn_cast<ProjNode>(p->getRegion()->getPredecessor(recIdx));
			if(!thenP || thenP->getIndex() != IfNode::thenProjIndex())
				return nullptr;
			IfNode* iff = dyn_cast<IfNode>(thenP->getProducer());
			if(!iff || iff->getControl() != p->getRegion())
				return nullptr;
			CompareNode* cmp = dyn_cast<CompareNode>(iff->getPredicate());
			if(!cmp || cmp->getLHS() != p || !isa<ConstantNode>(cmp->getRHS()))
				return nullptr;
			Opcode op = cmp->getOpcode();
			if(op != Opcode::Slt && op != Opcode::Sle)
				return nullptr;
			return cmp;
		}

		// k of u = p + k (null otherwise)
		ConstantNode* offsetOf(Node* u, PhiNode* p) {
			if(!u || u->getOpcode() != Opcode::Add)
				return nullptr;
			if(u->getInput(0) == p)
				return dyn_cast<ConstantNode>(u->getInput(1));
			if(u->getInput(1) == p)
				return dyn_cast<ConstantNode>(u->getInput(0));
			return nullptr;
		}

		B32 isSext64(Node* u) {
			return u->getOpcode() == Opcode::SExt && u->getType()->getIntWidth() == 64;
		}

		B32 widenableUse(Node* u, PhiNode* p, I64 lo, I64 top) {
			if(isSext64(u))
				return true;
			ConstantNode* c = offsetOf(u, p);
			if(!c)
				return false;
			I64 k = signExtend(c->getValue(), 32);
			B32 fits = lo + k >= INT32_MIN && top + k <= INT32_MAX;
			for(Node* s : u->getUsers())
				if(s != p && (!isSext64(s) || !fits))
					return false;
			return true;
		}

		// make u read q, the i64 IV of p
		void widenUse(Function& fn, Node* u, PhiNode* p, PhiNode* q, CompareNode* cmp, I64 bound) {
			Type* i64 = q->getType();
			if(u == cmp) {
				Node* rhs = constant(fn, i64, bound);
				cmp->replaceAllUsesWith(fn.make(cmp->getOpcode(), cmp->getType(), {q, rhs}));
			} else if(ConstantNode* c = offsetOf(u, p)) {
				Node* k = constant(fn, i64, signExtend(c->getValue(), 32));
				Node* sum = fn.add(q, k);
				List<Node*> sexts(u->getUsers().begin(), u->getUsers().end());
				for(Node* s : sexts)
					if(s != p)
						s->replaceAllUsesWith(sum);
			} else {
				u->replaceAllUsesWith(q);
			}
		}
	} // namespace detail

	// turn an i32 IV read only by its loop test, sexts and p + k sums into an i64 IV
	U32 StrengthReducePass::widen(Function& fn, PhiNode* p, I64 step, U32 recIdx) {
		CompareNode* cmp = detail::loopTest(p, recIdx);
		Node* init = p->getValue(1 - recIdx);
		if(!cmp || !isa<ConstantNode>(init) || p->getType()->getIntWidth() != 32)
			return 0;
		I64 lo = signExtend(cast<ConstantNode>(init)->getValue(), 32);
		I64 bound = signExtend(cast<ConstantNode>(cmp->getRHS())->getValue(), 32);
		I64 limit = cmp->getOpcode() == Opcode::Sle ? bound + 1 : bound;
		step = signExtend(step, 32);
		I64 top = std::max(lo, limit - 1 + step);
		if(step <= 0 || top > INT32_MAX)
			return 0;
		for(Node* u : p->getUsers())
			if(u != cmp && !detail::widenableUse(u, p, lo, top))
				return 0;

		Type* i64 = fn.types().getInt(64);
		Node* init64 = constant(fn, i64, lo);
		PhiNode* q = cast<PhiNode>(fn.make(Opcode::Phi, i64, {p->getRegion(), init64, init64}));
		q->setInput(1 + recIdx, fn.add(q, constant(fn, i64, step)));
		List<Node*> users(p->getUsers().begin(), p->getUsers().end());
		for(Node* u : users)
			detail::widenUse(fn, u, p, q, cmp, bound);
		if(DebugBody* dbg = fn.getDebug()) {
			dbg->retarget(p->getValue(recIdx), q->getValue(recIdx));
			dbg->retarget(p, q);
		}
		p->setInput(1 + recIdx, init); // p and its step are dead, cut their cycle
		return 1;
	}

	U32 StrengthReducePass::runOnFunction(Function& fn, const TargetInfo&) {
		U32 changed = 0;
		List<PhiNode*> phis;
		for(Node* n : fn)
			if(PhiNode* p = dyn_cast<PhiNode>(n))
				phis.push_back(p);

		for(PhiNode* p : phis) {
			I64 step;
			U32 recIdx;
			if(detail::matchLinearIV(p, step, recIdx))
				changed += widen(fn, p, step, recIdx);
		}

		if(changed)
			fn.eliminateDeadNodes();
		return changed;
	}
} // namespace rat
