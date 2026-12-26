#include "pass/opt/strength_reduce.h"

#include "ir/function.h"
#include "ir/node.h"
#include "pass/opt/fold.h"

namespace rat {
	namespace detail {
		constexpr U32 kInvariantDepth = 4;			 // pure ops between a loop bound and its leaves
		constexpr U32 kControlWalkBudget = 1024; // control nodes walked for dominance

		// the base of sum = base + offset or base - offset for a constant offset, null otherwise
		Node* offsetBase(Node* sum, I64& offset) {
			Node* base = nullptr;
			B32 isSub = matchVarConst(sum, Opcode::Sub, base, offset);
			if(!isSub && !matchVarConst(sum, Opcode::Add, base, offset)) return nullptr;
			if(!sum->getType()->isInt()) return nullptr;
			offset = signExtend(offset, sum->getType()->getIntWidth());
			if(isSub) offset = -offset;
			return base;
		}

		B32 isExtOf(Node* n, Node* of, Opcode ext) {
			return n->getOpcode() == ext && n->getInput(0) == of;
		}

		I64 extendValue(I64 v, U32 w, Opcode ext) {
			if(ext == Opcode::SExt) return signExtend(v, w);
			return (I64)maskW(v, w);
		}

		// a narrow int phi whose back edge value is p + step
		B32 matchLinearIV(CountedIV& iv) {
			PhiNode* p = iv.phi;
			Type* ty = p->getType();
			if(!ty->isInt() || ty->getIntWidth() < 8 || ty->getIntWidth() > 32) return false;
			if(p->getValueCount() != 2) return false;
			for(iv.recIdx = 0; iv.recIdx < 2; ++iv.recIdx)
				if(offsetBase(p->getValue(iv.recIdx), iv.step) == p) return true;
			return false;
		}

		IfNode* headerIf(RegionNode* header) {
			for(Node* user : header->getUsers())
				if(IfNode* iff = dyn_cast<IfNode>(user)) return iff;
			return nullptr;
		}

		// operand reads p as a number, through ext when it is wider
		// orderExt is the ext that matches the signedness of the loop test
		B32 readsIV(Node* operand, PhiNode* p, Opcode orderExt, Opcode& ext) {
			if(operand == p) {
				ext = orderExt;
				return true;
			}
			// boundMax needs a bound of at most 32 bits
			if(operand->getType()->getIntWidth() > 32) return false;
			ext = operand->getOpcode();
			return isExtOf(operand, p, Opcode::ZExt) || isExtOf(operand, p, orderExt);
		}

		// greatest number bound can hold in the signed or unsigned order of its type
		I64 boundMax(Node* bound, B32 isSigned) {
			U32 w = bound->getType()->getIntWidth();
			if(ConstantNode* boundConst = dyn_cast<ConstantNode>(bound))
				return extendValue(boundConst->getValue(), w, isSigned ? Opcode::SExt : Opcode::ZExt);
			if(ConvertNode* conv = dyn_cast<ConvertNode>(bound)) {
				U32 from = conv->getOperand()->getType()->getIntWidth();
				if(conv->getOpcode() == Opcode::ZExt) return (I64)maskW(-1, from);
				if(conv->getOpcode() == Opcode::SExt && isSigned) return (I64)maskW(-1, from - 1);
			}
			return (I64)maskW(-1, isSigned ? w - 1 : w);
		}

		// every path back from ctrl meets dom before the entry
		B32 dominatesCtrl(Node* dom, Node* ctrl) {
			List<Node*> work{ctrl};
			Set<Node*> seen{dom};
			while(!work.empty()) {
				Node* cur = work.back();
				work.pop_back();
				if(!cur || seen.size() > kControlWalkBudget) return false;
				if(!seen.insert(cur).second) continue;
				if(isa<RegionNode>(cur)) {
					for(U32 i = 0; i < cur->getInputCount(); ++i) work.push_back(cur->getInput(i));
				} else if(ProjNode* proj = dyn_cast<ProjNode>(cur)) {
					work.push_back(proj->getProducer()->getControlInput());
				} else {
					return false;
				}
			}
			return true;
		}

		// n has one value while the loop entered by entry runs, a header phi fails dominance
		B32 isLoopInvariant(Node* n, Node* entry, U32 depth) {
			if(isa<ConstantNode>(n)) return true;
			if(ProjNode* proj = dyn_cast<ProjNode>(n)) return isa<StartNode>(proj->getProducer());
			if(PhiNode* phi = dyn_cast<PhiNode>(n)) return dominatesCtrl(phi->getRegion(), entry);
			B32 pure = isa<BinaryNode>(n) || isa<UnaryNode>(n) || isa<ConvertNode>(n);
			if(!pure || depth == 0) return false;
			for(U32 i = 0; i < n->getInputCount(); ++i)
				if(!isLoopInvariant(n->getInput(i), entry, depth - 1)) return false;
			return true;
		}

		// the header test bounds p from above, its then arm reaches the back edge
		B32 matchTest(CountedIV& iv) {
			RegionNode* header = iv.phi->getRegion();
			IfNode* iff = headerIf(header);
			if(!iff) return false;
			CompareNode* test = dyn_cast<CompareNode>(iff->getPredicate());
			if(!test) return false;
			Opcode op = test->getOpcode();
			B32 isSigned = op == Opcode::Slt || op == Opcode::Sle;
			if(!isSigned && op != Opcode::Ult && op != Opcode::Ule) return false;
			iv.boundExt = isSigned ? Opcode::SExt : Opcode::ZExt;
			if(!readsIV(test->getLHS(), iv.phi, iv.boundExt, iv.ext)) return false;
			Node* entry = header->getPredecessor(1 - iv.recIdx);
			// profit filter only, a varying bound is rarely worth it
			if(!isLoopInvariant(test->getRHS(), entry, kInvariantDepth)) return false;
			ProjNode* thenArm = iff->projection(IfNode::thenProjIndex());
			if(!thenArm || !dominatesCtrl(thenArm, header->getPredecessor(iv.recIdx))) return false;
			B32 strict = op == Opcode::Slt || op == Opcode::Ult;
			iv.test = test;
			iv.bodyTop = boundMax(test->getRHS(), isSigned) - strict;
			return true;
		}

		// p + step never wraps when the back edge runs, by the test or by an nsw step
		B32 proveRange(CountedIV& iv) {
			U32 w = iv.phi->getType()->getIntWidth();
			B32 isSigned = iv.ext == Opcode::SExt;
			I64 half = (I64)1 << (w - 1);
			I64 typeMin = isSigned ? -half : 0;
			I64 typeMax = isSigned ? half - 1 : 2 * half - 1;
			B32 nsw = isSigned && cast<BinaryNode>(iv.phi->getValue(iv.recIdx))->isNsw();
			if(iv.step <= 0 || (iv.bodyTop + iv.step > typeMax && !nsw)) return false;

			I64 lo = typeMin; // least p anywhere
			I64 initTop = typeMax;
			if(ConstantNode* initConst = dyn_cast<ConstantNode>(iv.phi->getValue(1 - iv.recIdx))) {
				lo = extendValue(initConst->getValue(), w, iv.ext);
				initTop = lo;
			}
			I64 top = std::min(typeMax, std::max(initTop, iv.bodyTop + iv.step)); // greatest p anywhere
			iv.minOffset = typeMin - lo;
			iv.maxOffset = typeMax - top;
			return true;
		}

		// sum = p + offset that never wraps, so ext(sum) is q + offset
		B32 matchExactOffset(const CountedIV& iv, Node* sum, I64& offset) {
			if(offsetBase(sum, offset) != iv.phi) return false;
			if(iv.ext == Opcode::SExt && cast<BinaryNode>(sum)->isNsw()) return true;
			return offset >= iv.minOffset && offset <= iv.maxOffset;
		}

		// extensions of p or of an exact p + offset, with that offset
		List<Pair<Node*, I64>> removableExts(const CountedIV& iv) {
			PhiNode* p = iv.phi;
			List<Pair<Node*, I64>> exts;
			for(Node* user : p->getUsers()) {
				I64 offset;
				if(isExtOf(user, p, iv.ext)) {
					exts.push_back({user, 0});
				} else if(matchExactOffset(iv, user, offset)) {
					for(Node* extUser : user->getUsers())
						if(isExtOf(extUser, user, iv.ext)) exts.push_back({extUser, offset});
				}
			}
			return exts;
		}

		Node* widenValue(Function& fn, Node* n, Opcode ext) {
			Type* i64 = fn.types().getInt(64);
			if(ConstantNode* nConst = dyn_cast<ConstantNode>(n))
				return constant(fn, i64, extendValue(nConst->getValue(), n->getType()->getIntWidth(), ext));
			return fn.convert(ext, n, i64);
		}

		Node* truncTo(Function& fn, Node* n, Type* type) {
			if(n->getType() == type) return n;
			return fn.convert(Opcode::Trunc, n, type);
		}
	} // namespace detail

	// an i64 IV q == ext(p) replaces p, its test and extensions read q, every other use reads trunc(q)
	U32 StrengthReducePass::widen(Function& fn, const detail::CountedIV& iv) {
		List<Pair<Node*, I64>> exts = detail::removableExts(iv);
		if(exts.empty()) return 0; // no extension goes away
		PhiNode* p = iv.phi;
		Node* init64 = detail::widenValue(fn, p->getValue(1 - iv.recIdx), iv.ext);
		Type* i64 = init64->getType();
		PhiNode* q = cast<PhiNode>(fn.make(Opcode::Phi, i64, {p->getRegion(), init64, init64}));
		q->setInput(1 + iv.recIdx, fn.add(q, constant(fn, i64, iv.step)));
		Node* bound64 = detail::widenValue(fn, iv.test->getRHS(), iv.boundExt);
		iv.test->replaceAllUsesWith(fn.compare(iv.test->getOpcode(), q, bound64));
		for(auto [extUser, offset] : exts) {
			Node* wide = q;
			if(extUser->getInput(0) != p)
				wide = fn.add(q, constant(fn, i64, offset)); // ext of p + offset
			extUser->replaceAllUsesWith(detail::truncTo(fn, wide, extUser->getType()));
		}
		if(DebugBody* dbg = fn.getDebug()) {
			dbg->retarget(p->getValue(iv.recIdx), q->getValue(iv.recIdx));
			dbg->retarget(p, q);
		}
		p->replaceAllUsesWith(detail::truncTo(fn, q, p->getType()));
		return 1;
	}

	U32 StrengthReducePass::runOnFunction(Function& fn, const TargetInfo&) {
		U32 changed = 0;
		List<PhiNode*> phis;
		for(Node* n : fn)
			if(PhiNode* p = dyn_cast<PhiNode>(n)) phis.push_back(p);

		for(PhiNode* p : phis) {
			detail::CountedIV iv{p};
			if(detail::matchLinearIV(iv) && detail::matchTest(iv) && detail::proveRange(iv))
				changed += widen(fn, iv);
		}

		if(changed) fn.eliminateDeadNodes();
		return changed;
	}
} // namespace rat
