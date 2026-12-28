#include "pass/opt/fold.h"

#include "ir/function.h"
#include "ir/module.h"
#include "ir/node.h"
#include "ir/type.h"
#include "target/target.h"

namespace rat {
	namespace detail {
		U64 maskW(I64 v, U32 w) {
			if(w >= 64) return (U64)v;
			return (U64)v & (((U64)1 << w) - 1);
		}

		B32 isConstWithValue(Node* n, I64 want) {
			ConstantNode* c = dyn_cast<ConstantNode>(n);
			return c && c->getValue() == want;
		}

		I32 pow2Log(Node* n, U32 w) {
			ConstantNode* c = dyn_cast<ConstantNode>(n);
			if(!c) return -1;
			U64 u = maskW(c->getValue(), w);
			if(u == 0 || (u & (u - 1)) != 0) return -1;
			I32 k = countTrailingZeros64(u);
			return (k >= 1 && k < (I32)w) ? k : -1;
		}

		B32 matchVarConst(Node* n, Opcode want, Node*& base, I64& c) {
			BinaryNode* b = dyn_cast<BinaryNode>(n);
			if(!b || b->getOpcode() != want) return false;
			ConstantNode* k = dyn_cast<ConstantNode>(b->getRHS());
			base = b->getLHS();
			if(!k && (want == Opcode::Add || want == Opcode::Mul)) { // a constant on either side
				k = dyn_cast<ConstantNode>(b->getLHS());
				base = b->getRHS();
			}
			if(!k) return false;
			c = k->getValue();
			return true;
		}

		Node* mkBin(Function& fn, Opcode op, Type* ty, Node* x, I64 c, B32 nsw) {
			Node* b = fn.make(op, ty, {x, constant(fn, ty, c)});
			b->setFlag(NodeFlag::Nsw, nsw);
			return b;
		}

		U64 knownZero(Node* n, U32 depth, const KnownPhi* assumed) {
			Type* ty = n->getType();
			if(!ty->isInt()) return 0;
			U64 all = maskW(-1, ty->getIntWidth());
			if(ConstantNode* c = dyn_cast<ConstantNode>(n)) return ~(U64)c->getValue() & all;
			if(assumed && assumed->phi == n) return assumed->zero;
			if(depth >= kKnownZeroDepth) return 0;
			Opcode op = n->getOpcode();
			if(op == Opcode::Phi) return assumed ? 0 : knownZeroPhi(cast<PhiNode>(n));
			if(op == Opcode::ZExt || op == Opcode::Trunc) {
				Node* src = cast<ConvertNode>(n)->getOperand();
				if(!src->getType()->isInt()) return 0; // a ptr trunc
				U64 srcBits = maskW(-1, src->getType()->getIntWidth());
				return (knownZero(src, depth + 1, assumed) | ~srcBits) & all; // zext clears the top
			}
			if(op == Opcode::Select) {
				SelectNode* s = cast<SelectNode>(n);
				U64 t = knownZero(s->getTrue(), depth + 1, assumed);
				return t & knownZero(s->getFalse(), depth + 1, assumed);
			}
			if(!isBinaryOpcode(op)) return 0;
			BinaryNode* b = cast<BinaryNode>(n);
			if(isShiftOpcode(op) && !isa<ConstantNode>(b->getRHS())) return 0;
			U64 lhs = knownZero(b->getLHS(), depth + 1, assumed);
			if(isShiftOpcode(op)) return knownZeroShift(op, lhs, ty->getIntWidth(), b->getRHS());
			if(op == Opcode::And) return lhs | knownZero(b->getRHS(), depth + 1, assumed);
			if(op == Opcode::Or || op == Opcode::Xor)
				return lhs & knownZero(b->getRHS(), depth + 1, assumed);
			return 0;
		}

		U64 knownZeroShift(Opcode op, U64 zero, U32 w, Node* amount) {
			ConstantNode* k = dyn_cast<ConstantNode>(amount);
			if(!k || k->getValue() < 0 || k->getValue() >= (I64)w) return 0;
			U32 s = (U32)k->getValue();
			U64 all = maskW(-1, w);
			if(op == Opcode::Shl) return ((zero << s) | ((1ULL << s) - 1)) & all;
			B32 signZero = (zero >> (w - 1)) & 1;
			if(op == Opcode::AShr && !signZero) return zero >> s; // the copied sign is unknown
			return (zero >> s) | (all & ~(all >> s));
		}

		// guess all bits zero and shrink to what the inputs keep, a reproduced guess holds by induction
		// inputs restart the depth and see no other phi
		U64 knownZeroPhi(PhiNode* phi) {
			if(phi->getValueCount() > kKnownPhiInputs) return 0; // a wide merge costs too much per query
			KnownPhi guess{phi, maskW(-1, phi->getType()->getIntWidth())};
			for(U32 round = 0; round < kKnownPhiRounds; ++round) {
				U64 zero = guess.zero;
				for(U32 i = 0, e = phi->getValueCount(); i < e && zero; ++i)
					zero &= knownZero(phi->getValue(i), 0, &guess);
				if(zero == guess.zero) return zero;
				guess.zero = zero;
			}
			return 0;
		}

		// bits kept and above are known zero
		B32 highBitsZero(Node* n, U32 kept) {
			if(!n->getType()->isInt()) return false;
			U64 high = maskW(-1, n->getType()->getIntWidth()) & ~maskW(-1, kept);
			return (high & ~knownZero(n)) == 0;
		}

		Node* zextOrTrunc(Function& fn, Node* x, Type* ty) {
			U32 xw = x->getType()->getIntWidth(), w = ty->getIntWidth();
			if(xw == w) return x;
			return fn.convert(xw < w ? Opcode::ZExt : Opcode::Trunc, x, ty);
		}

		Node* operandOf(Node* n, Opcode op) {
			return n && n->getOpcode() == op ? n->getInput(0) : nullptr;
		}
	} // namespace detail

	Node* constant(Function& fn, Type* type, I64 value) { return fn.constInt(type, value); }

	B32 evalConst(Opcode op, const Type* from, const Type* to, I64 a, I64 b, I64& out) {
		U32 w = from->getIntWidth();
		U64 ua = detail::maskW(a, w), ub = detail::maskW(b, w);
		I64 sa = signExtend(a, w), sb = signExtend(b, w);
		I64 r;
		switch(op) {
		case Opcode::Add: r = (I64)((U64)a + (U64)b); break;
		case Opcode::Sub: r = (I64)((U64)a - (U64)b); break;
		case Opcode::Mul: r = (I64)((U64)a * (U64)b); break;
		case Opcode::And: r = a & b; break;
		case Opcode::Or: r = a | b; break;
		case Opcode::Xor: r = a ^ b; break;
		case Opcode::Shl:
		case Opcode::LShr:
		case Opcode::AShr:
			if(b < 0 || b >= (I64)w) return false;
			if(op == Opcode::Shl)
				r = (I64)((U64)a << b);
			else if(op == Opcode::LShr)
				r = (I64)(ua >> b);
			else
				r = sa >> b;
			break;
		case Opcode::Rotl:
		case Opcode::Rotr: {
			if(b < 0) return false;
			U32 c = (U32)((U64)b & (w - 1));
			if(op == Opcode::Rotr) c = c ? w - c : 0;
			r = (I64)(c ? ((ua << c) | (ua >> (w - c))) : ua);
			break;
		}
		case Opcode::SDiv:
		case Opcode::SRem:
			if(sb == 0 || (sa == INT64_MIN && sb == -1)) // div by 0 or INT_MIN-1
				return false;
			r = op == Opcode::SDiv ? sa / sb : sa % sb;
			break;
		case Opcode::UDiv:
		case Opcode::URem:
			if(ub == 0) return false;
			r = (I64)(op == Opcode::UDiv ? ua / ub : ua % ub);
			break;
		case Opcode::Neg: r = -a; break;
		case Opcode::Not: r = ~a; break;
		case Opcode::Clz:
		case Opcode::Ctz:
			// undefined at zero
			if(ua == 0) return false;
			if(op == Opcode::Clz)
				out = countLeadingZeros64(ua) - (64 - (I64)w);
			else
				out = countTrailingZeros64(ua);
			return true;
		case Opcode::Popcnt:
			for(out = 0; ua != 0; ua &= ua - 1) ++out;
			return true;
		case Opcode::Bswap:
			r = 0;
			for(U32 n = 0; n < w; n += 8) r = (I64)(((U64)r << 8) | ((ua >> n) & 0xff));
			break;
		case Opcode::Eq: r = ua == ub; break;
		case Opcode::Ne: r = ua != ub; break;
		case Opcode::Slt: r = sa < sb; break;
		case Opcode::Sle: r = sa <= sb; break;
		case Opcode::Ult: r = ua < ub; break;
		case Opcode::Ule: r = ua <= ub; break;
		case Opcode::Trunc: r = a; break;
		case Opcode::SExt: r = sa; break;
		case Opcode::ZExt: r = (I64)ua; break;
		default: return false;
		}
		out = normalizeConst(r, to->getIntWidth());
		return true;
	}

	namespace detail {
		Node* foldBinaryIdentity(Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, Node* rhs) {
			switch(op) {
			case Opcode::Sub:
			case Opcode::Xor:
				if(isZeroConst(rhs)) return lhs;
				if(lhs == rhs) return constant(fn, ty, 0);
				break;
			case Opcode::Mul:
				if(isConstWithValue(rhs, 1)) return lhs;
				if(isZeroConst(rhs)) return constant(fn, ty, 0);
				break;
			case Opcode::And:
				if(lhs == rhs || isAllOnesConst(rhs, w)) return lhs;
				if(isZeroConst(rhs)) return constant(fn, ty, 0);
				if(ConstantNode* mask = dyn_cast<ConstantNode>(rhs)) // only clears known zero bits
					if((maskW(~mask->getValue(), w) & ~knownZero(lhs)) == 0) return lhs;
				if(Node* r = foldMaskOfTrunc(fn, ty, lhs, rhs)) return r;
				return foldSExtMask(fn, ty, lhs, rhs);
			case Opcode::Or:
				if(lhs == rhs || isZeroConst(rhs)) return lhs;
				if(isAllOnesConst(rhs, w)) return constant(fn, ty, -1);
				return foldRotate(fn, w, lhs, rhs);
			case Opcode::Add:
			case Opcode::Shl:
			case Opcode::LShr:
			case Opcode::AShr:
				if(isZeroConst(rhs)) return lhs;
				break;
			default: break;
			}
			return nullptr;
		}

		// sext(x) & (2^sw-1) == zext(x)
		Node* foldSExtMask(Function& fn, Type* ty, Node* lhs, Node* rhs) {
			ConvertNode* cv = dyn_cast<ConvertNode>(lhs);
			if(!cv || cv->getOpcode() != Opcode::SExt) return nullptr;
			Type* srcTy = cv->getOperand()->getType();
			if(!srcTy || !srcTy->isInt() || srcTy->getIntWidth() >= 64) return nullptr;
			ConstantNode* mc = dyn_cast<ConstantNode>(rhs);
			if(!mc || (U64)mc->getValue() != ((1ULL << srcTy->getIntWidth()) - 1)) return nullptr;
			return fn.make(Opcode::ZExt, ty, {cv->getOperand()});
		}

		// ext(trunc x) & m == resize(x) & m when m only reads bits the trunc kept
		Node* foldMaskOfTrunc(Function& fn, Type* ty, Node* lhs, Node* rhs) {
			Node* trunc = operandOf(lhs, Opcode::ZExt);
			if(!trunc) trunc = operandOf(lhs, Opcode::SExt);
			Node* x = operandOf(trunc, Opcode::Trunc);
			ConstantNode* mask = dyn_cast<ConstantNode>(rhs);
			if(!x || !mask || !x->getType()->isInt()) return nullptr;
			if((U64)mask->getValue() & ~maskW(-1, trunc->getType()->getIntWidth())) return nullptr;
			return fn.binary(Opcode::And, zextOrTrunc(fn, x, ty), rhs);
		}

		// op(zext a, zext b) == zext(op(a, b)) and op(a & m, b & m) == op(a, b) & m
		// the zext form is i1 only, an i8 or i16 op would lose the free zero upper bits of x86 loads
		Node* foldBitwiseFactor(Function& fn, Opcode op, Type* ty, Node* lhs, Node* rhs) {
			if(op != Opcode::And && op != Opcode::Or && op != Opcode::Xor) return nullptr;
			if(lhs->getUsers().size() != 1 || rhs->getUsers().size() != 1) return nullptr; // no growth
			Node* a = operandOf(lhs, Opcode::ZExt);
			Node* b = operandOf(rhs, Opcode::ZExt);
			if(a && b && a->getType()->isInt(1) && b->getType()->isInt(1))
				return fn.zext(fn.binary(op, a, b), ty);
			I64 ma, mb;
			if(!matchVarConst(lhs, Opcode::And, a, ma) || !matchVarConst(rhs, Opcode::And, b, mb))
				return nullptr;
			if(maskW(ma, ty->getIntWidth()) != maskW(mb, ty->getIntWidth())) return nullptr;
			return mkBin(fn, Opcode::And, ty, fn.binary(op, a, b), ma);
		}

		B32 matchRangeBound(Node* cmp, RangeBound& bound) {
			Opcode op = cmp->getOpcode();
			if(op != Opcode::Slt && op != Opcode::Sle && op != Opcode::Ult && op != Opcode::Ule)
				return false;
			CompareNode* c = cast<CompareNode>(cmp);
			ConstantNode* k = dyn_cast<ConstantNode>(c->getLHS());
			bound.isLower = k != nullptr; // k <= x
			bound.x = bound.isLower ? c->getRHS() : c->getLHS();
			if(!k) k = dyn_cast<ConstantNode>(c->getRHS());
			if(!k || isa<ConstantNode>(bound.x) || !bound.x->getType()->isInt()) return false;
			U32 w = bound.x->getType()->getIntWidth();
			bound.bias = op == Opcode::Slt || op == Opcode::Sle ? 1ULL << (w - 1) : 0;
			bound.value = maskW(k->getValue(), w) ^ bound.bias;
			if(op == Opcode::Sle || op == Opcode::Ule) return true;
			// k < x is x >= k + 1 and x < k is x <= k - 1, unless that steps out of the type
			U64 edge = bound.isLower ? maskW(-1, w) : 0;
			if(bound.value == edge) return false;
			bound.value = bound.isLower ? bound.value + 1 : bound.value - 1;
			return true;
		}

		// lo <= x && x <= hi == (x - lo) <=u (hi - lo)
		// the sub maps [lo, hi] onto [0, hi - lo] and all other values above it
		Node* foldRangeCheck(Function& fn, Node* lhs, Node* rhs) {
			RangeBound lo, hi;
			if(!matchRangeBound(lhs, lo) || !matchRangeBound(rhs, hi)) return nullptr;
			if(lo.isLower == hi.isLower || lo.x != hi.x || lo.bias != hi.bias) return nullptr;
			if(!lo.isLower) std::swap(lo, hi);
			if(lo.value > hi.value) return nullptr; // empty, left alone
			Type* ty = lo.x->getType();
			Node* offset = mkBin(fn, Opcode::Sub, ty, lo.x, (I64)(lo.value ^ lo.bias));
			return fn.compare(Opcode::Ule, offset, constant(fn, ty, (I64)(hi.value - lo.value)));
		}

		// (x<<c)|(x>>(w-c)) == rotate (32/64-bit only, one rol/ror)
		Node* foldRotate(Function& fn, U32 w, Node* lhs, Node* rhs) {
			if(w != 32 && w != 64) return nullptr;
			BinaryNode* bl = dyn_cast<BinaryNode>(lhs);
			BinaryNode* br = dyn_cast<BinaryNode>(rhs);
			if(!bl || !br) return nullptr;
			if(bl->getOpcode() == Opcode::LShr && br->getOpcode() == Opcode::Shl) std::swap(bl, br);
			if(bl->getOpcode() != Opcode::Shl || br->getOpcode() != Opcode::LShr) return nullptr;
			if(bl->getLHS() != br->getLHS()) return nullptr;
			ConstantNode* cl = dyn_cast<ConstantNode>(bl->getRHS());
			ConstantNode* cr = dyn_cast<ConstantNode>(br->getRHS());
			if(!cl || !cr || cl->getValue() <= 0 || cr->getValue() <= 0) return nullptr;
			if(cl->getValue() + cr->getValue() != (I64)w) return nullptr;
			return fn.binary(Opcode::Rotr, br->getLHS(), br->getRHS());
		}

		// nsw holds when both ops have it and the folded constant is exact, the k != sum test
		// proves that below 64 bits
		Node* foldBinaryReassoc(
				Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, ConstantNode* cr, B32 nsw) {
			if(!cr) return nullptr;
			Node* base;
			I64 c1;
			if(op == Opcode::Add || op == Opcode::Sub) {
				U64 t2 = op == Opcode::Sub ? (U64)0 - (U64)cr->getValue() : (U64)cr->getValue();
				for(Opcode inner : {Opcode::Add, Opcode::Sub}) {
					if(!matchVarConst(lhs, inner, base, c1)) continue;
					U64 t1 = inner == Opcode::Sub ? (U64)0 - (U64)c1 : (U64)c1;
					I64 sum = (I64)(t1 + t2);
					I64 k = normalizeConst(sum, w);
					if(w > 1 && w < 64 && k != sum) return nullptr;
					if(k == 0) return base;
					B32 keep = nsw && w < 64 && cast<BinaryNode>(lhs)->isNsw();
					return mkBin(fn, Opcode::Add, ty, base, k, keep); // sub-by-const normalizes to add
				}
			}
			if(op == Opcode::Mul && matchVarConst(lhs, Opcode::Mul, base, c1)) {
				I64 product = (I64)((U64)c1 * (U64)cr->getValue());
				I64 k = normalizeConst(product, w);
				if(w > 1 && w < 64 && k != product) return nullptr;
				if(k == 0) return constant(fn, ty, 0);
				if(k == 1) return base;
				B32 keep = nsw && w < 64 && cast<BinaryNode>(lhs)->isNsw();
				return mkBin(fn, Opcode::Mul, ty, base, k, keep);
			}
			return nullptr;
		}

		// hacker's delight 10-9
		MagicU32 magicU32(U32 d) {
			B32 add = false;
			U32 nc = (U32)-1 - (U32)(-(I64)d) % d;
			U32 p = 31;
			U32 q1 = 0x80000000u / nc, r1 = 0x80000000u - q1 * nc;
			U32 q2 = 0x7FFFFFFFu / d, r2 = 0x7FFFFFFFu - q2 * d;
			U32 delta;
			do {
				p = p + 1;
				if(r1 >= nc - r1) {
					q1 = 2 * q1 + 1;
					r1 = 2 * r1 - nc;
				} else {
					q1 = 2 * q1;
					r1 = 2 * r1;
				}
				if(r2 + 1 >= d - r2) {
					if(q2 >= 0x7FFFFFFFu) add = true;
					q2 = 2 * q2 + 1;
					r2 = 2 * r2 + 1 - d;
				} else {
					if(q2 >= 0x80000000u) add = true;
					q2 = 2 * q2;
					r2 = 2 * r2 + 1;
				}
				delta = d - 1 - r2;
			} while(p < 64 && (q1 < delta || (q1 == delta && r1 == 0)));
			return {q2 + 1, p - 32, add};
		}

		// hacker's delight 10-4
		MagicS32 magicS32(I32 d) {
			const U32 two31 = 0x80000000u;
			U32 ad = (U32)(d < 0 ? -(I64)d : d);
			U32 t = two31 + ((U32)d >> 31);
			U32 anc = t - 1 - t % ad;
			U32 p = 31;
			U32 q1 = two31 / anc, r1 = two31 - q1 * anc;
			U32 q2 = two31 / ad, r2 = two31 - q2 * ad;
			U32 delta;
			do {
				p = p + 1;
				q1 = 2 * q1;
				r1 = 2 * r1;
				if(r1 >= anc) {
					q1 = q1 + 1;
					r1 = r1 - anc;
				}
				q2 = 2 * q2;
				r2 = 2 * r2;
				if(r2 >= ad) {
					q2 = q2 + 1;
					r2 = r2 - ad;
				}
				delta = ad - r2;
			} while(q1 < delta || (q1 == delta && r1 == 0));
			I32 m = (I32)(q2 + 1);
			return {d < 0 ? -m : m, p - 32};
		}

		// x udiv d as a multiply-shift over a 64-bit widening (w == 32, d not a
		// power of two, d >= 3)
		Node* buildUDivByConst(Function& fn, Type* ty, Node* x, U32 d) {
			Type* i64 = fn.types().getInt(64);
			MagicU32 mg = magicU32(d);
			Node* x64 = fn.make(Opcode::ZExt, i64, {x});
			Node* prod = mkBin(fn, Opcode::Mul, i64, x64, (I64)(U64)mg.m);
			Node* q64;
			if(!mg.a) {
				q64 = mkBin(fn, Opcode::LShr, i64, prod, 32 + (I64)mg.s);
			} else { // 33-bit constant, t = hi32(prod), q = (((x - t) >> 1) + t) >> (s - 1)
				Node* t = mkBin(fn, Opcode::LShr, i64, prod, 32);
				Node* one = constant(fn, i64, 1);
				Node* half = fn.lshr(fn.sub(x64, t), one);
				Node* shift = constant(fn, i64, (I64)mg.s - 1);
				q64 = fn.lshr(fn.add(half, t), shift);
			}
			return fn.make(Opcode::Trunc, ty, {q64});
		}

		// x sdiv d as a multiply-shift over a 64-bit widening (w == 32, |d| >= 2,
		// d != INT32_MIN)
		Node* buildSDivByConst(Function& fn, Type* ty, Node* x, I32 d) {
			Type* i64 = fn.types().getInt(64);
			MagicS32 mg = magicS32(d);
			Node* x64 = fn.make(Opcode::SExt, i64, {x});
			Node* hi = constant(fn, i64, 32);
			Node* prod = mkBin(fn, Opcode::Mul, i64, x64, mg.m);
			Node* q0 = fn.ashr(prod, hi);
			if(d > 0 && mg.m < 0)
				q0 = fn.add(q0, x64);
			else if(d < 0 && mg.m > 0)
				q0 = fn.sub(q0, x64);
			Node* q = mkBin(fn, Opcode::AShr, i64, q0, (I64)mg.s);
			Node* sign = mkBin(fn, Opcode::LShr, i64, q, 63);
			q = fn.add(q, sign); // add 1 if the quotient is negative
			return fn.make(Opcode::Trunc, ty, {q});
		}

		// x sdiv 2^k via bias-and-shift, any width, k in [1, w-2]
		Node* buildSDivByPow2(Function& fn, Type* ty, Node* x, U32 w, I32 k) {
			Node* sign = mkBin(fn, Opcode::AShr, ty, x, (I64)w - 1);
			Node* bias = mkBin(fn, Opcode::LShr, ty, sign, (I64)w - k);
			Node* shift = constant(fn, ty, k);
			return fn.ashr(fn.add(x, bias), shift);
		}

		// quotient expansion for any supported constant divisor, or nullptr
		Node* buildDivByConst(Function& fn, Opcode op, Type* ty, U32 w, Node* x, ConstantNode* c) {
			if(op == Opcode::UDiv || op == Opcode::URem) {
				if(w != 32) return nullptr; // magic-number path is 32-bit only
				U32 d = (U32)maskW(c->getValue(), w);
				if(d < 3 || (d & (d - 1)) == 0)
					return nullptr; // 0/1/2 and powers of two are handled elsewhere
				return buildUDivByConst(fn, ty, x, d);
			}
			if(w < 2 || w > 64) return nullptr;
			I64 d = signExtend(c->getValue(), w);
			I64 mostNegative = -((I64)1 << (w - 1));
			if(d == 0 || d == 1 || d == -1 || d == mostNegative) return nullptr;
			if(d > 0 && (d & (d - 1)) == 0)
				return buildSDivByPow2(fn, ty, x, w, countTrailingZeros64((U64)d));
			if(w != 32) return nullptr;
			return buildSDivByConst(fn, ty, x, (I32)d);
		}

		Node*
		foldBinaryStrength(Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, Node* rhs, B32 nsw) {
			switch(op) {
			case Opcode::Mul:
				if(I32 k = pow2Log(rhs, w); k > 0) // x * -2^(w-1) is no nsw shl by w - 1
					return mkBin(fn, Opcode::Shl, ty, lhs, k, nsw && k < (I32)w - 1);
				break;
			case Opcode::UDiv:
				if(I32 k = pow2Log(rhs, w); k > 0) return mkBin(fn, Opcode::LShr, ty, lhs, k);
				[[fallthrough]];
			case Opcode::SDiv:
				if(ConstantNode* c = dyn_cast<ConstantNode>(rhs))
					return buildDivByConst(fn, op, ty, w, lhs, c);
				break;
			case Opcode::URem:
				if(I32 k = pow2Log(rhs, w); k > 0)
					return mkBin(fn, Opcode::And, ty, lhs, (I64)((1ULL << k) - 1));
				[[fallthrough]];
			case Opcode::SRem:
				if(ConstantNode* c = dyn_cast<ConstantNode>(rhs))
					if(Node* q = buildDivByConst(fn, op, ty, w, lhs, c)) // r = x - (x / d) * d
						return fn.sub(lhs, mkBin(fn, Opcode::Mul, ty, q, c->getValue()));
				break;
			default: break;
			}
			return nullptr;
		}

		Node*
		foldShiftOfShift(Function& fn, Opcode op, Type* ty, U32 w, Node* lhs, Node* rhs, B32 nsw) {
			if(!isShiftOpcode(op)) return nullptr;
			BinaryNode* in = dyn_cast<BinaryNode>(lhs);
			ConstantNode* cb = dyn_cast<ConstantNode>(rhs);
			if(!in || in->getOpcode() != op || !cb) return nullptr;
			ConstantNode* ca = dyn_cast<ConstantNode>(in->getRHS());
			if(!ca) return nullptr;
			I64 a = ca->getValue(), b = cb->getValue();
			if(a < 0 || a >= (I64)w || b < 0 || b >= (I64)w) return nullptr;
			Node* x = in->getLHS();
			if(a + b < (I64)w) return mkBin(fn, op, ty, x, a + b, nsw && in->isNsw());
			if(op == Opcode::AShr) return mkBin(fn, Opcode::AShr, ty, x, w - 1);
			return constant(fn, ty, 0);
		}

		Node* foldBinary(Function& fn, Opcode op, Node* lhs, Node* rhs, B32 nsw) {
			Type* ty = lhs->getType();
			if(ty->isPtr()) {
				// the int rules do not apply to ptr arithmetic, only fold a zero offset
				if((op == Opcode::Add || op == Opcode::Sub) && isZeroConst(rhs)) return lhs;
				return nullptr;
			}
			if(!ty->isInt()) return nullptr;
			U32 w = ty->getIntWidth();
			ConstantNode* cl = dyn_cast<ConstantNode>(lhs);
			ConstantNode* cr = dyn_cast<ConstantNode>(rhs);
			if(cl && cr) {
				I64 res;
				if(!evalConst(op, ty, ty, cl->getValue(), cr->getValue(), res)) return nullptr;
				return constant(fn, ty, res);
			}

			// move a lone constant of a commutative op to the RHS, the rules below only check there
			if(cl && !cr && getOpcodeInfo(op).isCommutative) {
				std::swap(lhs, rhs);
				std::swap(cl, cr);
			}

			if(op == Opcode::And && w == 1)
				if(Node* r = foldRangeCheck(fn, lhs, rhs)) return r;
			if(Node* r = foldBinaryIdentity(fn, op, ty, w, lhs, rhs)) return r;
			if(Node* r = foldBitwiseFactor(fn, op, ty, lhs, rhs)) return r;
			if(Node* r = foldBinaryReassoc(fn, op, ty, w, lhs, cr, nsw)) return r;
			if(Node* r = foldBinaryStrength(fn, op, ty, w, lhs, rhs, nsw)) return r;
			return foldShiftOfShift(fn, op, ty, w, lhs, rhs, nsw);
		}

		Node* foldUnary(Function& fn, Opcode op, Node* operand) {
			ConstantNode* c = dyn_cast<ConstantNode>(operand);
			Type* ty = operand->getType();
			if(!c || !ty->isInt()) return nullptr;
			I64 r;
			if(!evalConst(op, ty, ty, c->getValue(), 0, r)) return nullptr;
			return constant(fn, ty, r);
		}

		Node* foldCompare(Function& fn, Opcode op, Node* lhs, Node* rhs) {
			B32 isPtr = lhs->getType()->isPtr();
			Type* ty = isPtr ? fn.types().getInt(TargetInfo::kPointerSizeInBits) : lhs->getType();
			if(!ty->isInt()) return nullptr;
			ConstantNode* cl = dyn_cast<ConstantNode>(lhs);
			ConstantNode* cr = dyn_cast<ConstantNode>(rhs);
			if((cl && cr) || lhs == rhs) { // x op x folds like 0 op 0
				I64 a = cl ? cl->getValue() : 0;
				I64 b = cr ? cr->getValue() : 0;
				I64 res;
				if(!evalConst(op, ty, fn.boolTy(), a, b, res)) return nullptr;
				return fn.constBool(res != 0);
			}
			if(isPtr) return foldPtrCompare(fn, op, lhs, rhs);
			return foldBoolRetest(fn, op, lhs, cr);
		}

		// a frame slot or a symbol defined here is never null, an extern may be weak
		B32 isNonNullPtr(const Module& mod, Node* n) {
			if(isa<AllocNode>(n)) return true;
			GlobalNode* global = dyn_cast<GlobalNode>(n);
			if(!global) return false;
			const String& symbol = global->getSymbol();
			return mod.getGlobal(symbol) || mod.getFunction(symbol);
		}

		// a non-null address against null, two constants fold in foldCompare
		Node* foldPtrCompare(Function& fn, Opcode op, Node* lhs, Node* rhs) {
			if(op != Opcode::Eq && op != Opcode::Ne) return nullptr;
			if(isZeroConst(lhs)) std::swap(lhs, rhs);
			if(!isZeroConst(rhs) || !isNonNullPtr(fn.getModule(), lhs)) return nullptr;
			return fn.constBool(op == Opcode::Ne);
		}

		// an i1 (possibly zero-extended) compared with 0 or 1 is the i1 itself or its complement
		Node* foldBoolRetest(Function& fn, Opcode op, Node* lhs, ConstantNode* cr) {
			if((op != Opcode::Eq && op != Opcode::Ne) || !cr) return nullptr;
			if(cr->getValue() != 0 && cr->getValue() != 1) return nullptr;
			Node* boolean = nullptr;
			if(lhs->getType()->getIntWidth() == 1) {
				boolean = lhs;
			} else if(ConvertNode* cv = dyn_cast<ConvertNode>(lhs)) {
				if(cv->getOpcode() == Opcode::ZExt && cv->getOperand()->getType()->isInt(1))
					boolean = cv->getOperand();
			}
			if(!boolean) return nullptr;
			// (b != 0) == b, (b == 1) == b, the other two are the complement
			if((op == Opcode::Ne) == (cr->getValue() == 0)) return boolean;
			return fn.binary(Opcode::Xor, boolean, constant(fn, boolean->getType(), 1));
		}

		Node* foldConvert(Function& fn, Opcode op, Node* operand, Type* destType) {
			if(operand->getType() == destType) return operand;
			if(op == Opcode::Bitcast) return foldBitcast(fn, operand, destType);
			if(ConvertNode* inner = dyn_cast<ConvertNode>(operand))
				return foldConvertChain(fn, op, inner, destType);
			ConstantNode* c = dyn_cast<ConstantNode>(operand);
			if(!c || !operand->getType()->isInt() || !destType->isInt()) return nullptr;
			I64 r;
			if(!evalConst(op, operand->getType(), destType, c->getValue(), 0, r)) return nullptr;
			return constant(fn, destType, r);
		}

		// int resize chains collapse onto the innermost value
		Node* foldConvertChain(Function& fn, Opcode op, ConvertNode* inner, Type* destType) {
			Opcode innerOp = inner->getOpcode();
			Node* x = inner->getOperand();
			Type* xTy = x->getType();
			if(!xTy->isInt() || !destType->isInt() || !inner->getType()->isInt()) return nullptr;
			U32 iw = inner->getType()->getIntWidth();
			if(op == Opcode::Trunc) {
				if(destType->getIntWidth() <= xTy->getIntWidth()) return zextOrTrunc(fn, x, destType);
				return fn.convert(innerOp, x, destType);
			}
			if(innerOp != Opcode::Trunc && inner->getUsers().size() != 1)
				return nullptr; // a shared ext keeps one register for both widths
			if(op == innerOp) return fn.convert(op, x, destType);
			if(op == Opcode::SExt && innerOp == Opcode::ZExt) // the sign bit is a zero
				return fn.convert(Opcode::ZExt, x, destType);
			if(op != Opcode::ZExt || innerOp != Opcode::Trunc) return nullptr;
			if(highBitsZero(x, iw)) return zextOrTrunc(fn, x, destType); // the trunc dropped only zeros
			// a wider mask needs more than an imm32
			if(xTy == destType && iw < 32) return mkBin(fn, Opcode::And, destType, x, (I64)maskW(-1, iw));
			return nullptr;
		}

		Node* foldSelect(Function& fn, SelectNode* s) {
			Node* cond = s->getCondition();
			Node* t = s->getTrue();
			Node* f = s->getFalse();
			if(t == f) return t;
			if(ConstantNode* c = dyn_cast<ConstantNode>(cond)) return c->getValue() != 0 ? t : f;
			if(Node* r = foldSelectOfBool(fn, s->getType(), cond, t, f)) return r;
			if(Node* r = foldSelectOfBit(fn, cond, t, f)) return r;
			return foldSelectOfTruncs(fn, cond, t, f);
		}

		// select(c, 1, 0) == zext c, select(c, 0, 1) == zext !c
		// select(c, zext bit, 0) == zext(c & bit)
		Node* foldSelectOfBool(Function& fn, Type* ty, Node* cond, Node* t, Node* f) {
			if(!ty->isInt()) return nullptr; // an int select has an i1 cond
			Node* boolean = nullptr;
			Node* bit = operandOf(t, Opcode::ZExt);
			if(isConstWithValue(t, 1) && isZeroConst(f))
				boolean = cond;
			else if(isZeroConst(t) && isConstWithValue(f, 1))
				boolean = fn.binary(Opcode::Xor, cond, fn.constBool(true));
			else if(bit && bit->getType()->isInt(1) && isZeroConst(f))
				boolean = fn.binary(Opcode::And, cond, bit);
			if(!boolean || ty->isInt(1)) return boolean;
			return fn.zext(boolean, ty);
		}

		// b when cond is b != 0 or b == 1 and b is 0 or 1
		Node* boolSource(Node* cond) {
			Opcode op = cond->getOpcode();
			if(op != Opcode::Eq && op != Opcode::Ne) return nullptr;
			CompareNode* c = cast<CompareNode>(cond);
			Node* b = c->getLHS();
			B32 testsOne = isConstWithValue(c->getRHS(), op == Opcode::Eq ? 1 : 0);
			return testsOne && highBitsZero(b, 1) ? b : nullptr;
		}

		// select(c, x | 2^k, x) == x | (b << k) when c tests the 0 or 1 value b
		Node* foldSelectOfBit(Function& fn, Node* cond, Node* t, Node* f) {
			BinaryNode* setBit = dyn_cast<BinaryNode>(t);
			if(!setBit || setBit->getOpcode() != Opcode::Or || setBit->getLHS() != f) return nullptr;
			if(!f->getType()->isInt()) return nullptr;
			I32 k = pow2Log(setBit->getRHS(), f->getType()->getIntWidth());
			if(k < 0) return nullptr;
			Node* b = boolSource(cond);
			if(!b || b->getType() != f->getType()) return nullptr;
			return fn.binary(Opcode::Or, f, mkBin(fn, Opcode::Shl, f->getType(), b, k));
		}

		// select(c, trunc a, trunc b) == trunc(select(c, a, b))
		Node* foldSelectOfTruncs(Function& fn, Node* cond, Node* t, Node* f) {
			Node* a = operandOf(t, Opcode::Trunc);
			Node* b = operandOf(f, Opcode::Trunc);
			if(!a || !b || a->getType() != b->getType() || !a->getType()->isInt()) return nullptr;
			Node* wide = fn.make(Opcode::Select, a->getType(), {cond, a, b});
			return fn.convert(Opcode::Trunc, wide, t->getType());
		}

		// phi -> trunc(wide phi) for a zext user, when zero-high truncs are at least the new zexts
		Node* widenPhi(Function& fn, PhiNode* phi) {
			if(!phi->getType()->isInt()) return nullptr;
			U64 triedWidths = 0; // bit w - 1 once an i<w> user was tried
			for(Node* u : phi->getUsers()) {
				if(u->getOpcode() != Opcode::ZExt || !u->getType()->isInt()) continue;
				U64 widthBit = 1ULL << (u->getType()->getIntWidth() - 1);
				if(triedWidths & widthBit) continue;
				triedWidths |= widthBit;
				if(Node* r = widenPhiTo(fn, phi, u->getType())) return r;
			}
			return nullptr;
		}

		Node* widenPhiTo(Function& fn, PhiNode* phi, Type* wide) {
			U32 narrowWidth = phi->getType()->getIntWidth();
			U32 wideInputs = 0, newZExts = 0;
			Function::Nodes values;
			for(U32 i = 0, e = phi->getValueCount(); i < e; ++i) {
				Node* v = phi->getValue(i);
				Node* x = operandOf(v, Opcode::Trunc);
				// a wide input when the trunc dropped only zeros
				B32 isWide = x && x->getType() == wide && highBitsZero(x, narrowWidth);
				if(isWide)
					++wideInputs;
				else if(!isa<ConstantNode>(v))
					++newZExts;
				values.push_back(isWide ? x : v);
			}
			if(wideInputs == 0 || newZExts > wideInputs) return nullptr;
			for(Node*& v : values)
				if(v->getType() != wide) v = fn.zext(v, wide); // a constant zext folds next round
			PhiNode* widePhi = fn.phi(wide, phi->getRegion(), values);
			return fn.convert(Opcode::Trunc, widePhi, phi->getType());
		}

		// bitcast(bitcast x) == bitcast x, a constant keeps its bits
		Node* foldBitcast(Function& fn, Node* operand, Type* destType) {
			if(Node* x = operandOf(operand, Opcode::Bitcast)) // the same type folds next round
				return fn.convert(Opcode::Bitcast, x, destType);
			ConstantNode* c = dyn_cast<ConstantNode>(operand);
			if(!c) return nullptr;
			I64 bits = c->getValue();
			if(destType->isInt()) return constant(fn, destType, bits);
			// f32 bits are zero-extended, a ptr keeps the raw bits
			if(destType->isFloat()) bits = (I64)maskW(bits, destType->getFloatWidth());
			return fn.constInt(destType, bits);
		}

		Node* simplify(Function& fn, Node* n) {
			Opcode op = n->getOpcode();
			Node* r = nullptr;
			if(op == Opcode::Phi) {
				r = widenPhi(fn, cast<PhiNode>(n));
			} else if(op == Opcode::Select) {
				r = foldSelect(fn, cast<SelectNode>(n));
			} else if(isBinaryOpcode(op)) {
				BinaryNode* b = cast<BinaryNode>(n);
				r = foldBinary(fn, op, b->getLHS(), b->getRHS(), b->isNsw());
			} else if(isUnaryOpcode(op)) {
				r = foldUnary(fn, op, cast<UnaryNode>(n)->getOperand());
			} else if(isCompareOpcode(op)) {
				CompareNode* c = cast<CompareNode>(n);
				r = foldCompare(fn, op, c->getLHS(), c->getRHS());
			} else if(isConvertOpcode(op)) {
				r = foldConvert(fn, op, cast<ConvertNode>(n)->getOperand(), n->getType());
			}
			return r ? r : n;
		}
	} // namespace detail

	inline void FoldPass::push(Node* n) {
		Opcode op = n->getOpcode();
		if(!isArithmeticOpcode(op) && op != Opcode::Select && op != Opcode::Phi) return;
		U32 id = n->getId();
		if(id >= queued.size()) queued.resize(id + 1, 0);
		if(queued[id]) return;
		queued[id] = 1;
		work.push_back(n);
	}

	void FoldPass::pushFresh(const Function& fn) {
		for(; fresh < fn.size(); ++fresh) push(fn.begin()[fresh]);
	}

	U32 FoldPass::runOnFunction(Function& fn, const TargetInfo&) {
		U32 changed = 0;
		fresh = fn.size();
		work.clear();
		work.reserve(fn.size());
		queued.assign(fn.idBound(), 0);
		for(Node* n : fn) push(n);

		for(U32 i = 0; i < work.size(); ++i) {
			Node* n = work[i];
			queued[n->getId()] = 0;
			if(!n->hasUsers()) continue;
			Node* s = detail::simplify(fn, n);
			if(s == n) continue;
			n->replaceAllUsesWith(s);
			++changed;
			push(s);
			for(Node* u : s->getUsers()) push(u);
			pushFresh(fn);
		}

		if(changed) fn.eliminateDeadNodes();
		return changed;
	}
} // namespace rat
