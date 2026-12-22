#include "pass/emit/x86/x86_encode.h"

#include "codegen/machine_function.h"

namespace rat {
	using namespace x86;

	void X86EncodePass::emitCopy(const MachineInstr& in) {
		const MachineOperand& d = in.defs[0];
		const MachineOperand& s = in.uses[0];
		assert(d.isPhys() && s.isPhys() && "regalloc leaves only reg to reg copies");
		if(X86Target::isXmm(d.phys)) return copyXmm(xmmOf(d), xmmOf(s));
		readGp(s, gpOf(d));
	}

	// mov r32 zero-extends, mov r/m64 sign-extends an imm32, else the full imm64
	void X86EncodePass::emitLoadImm(const MachineInstr& in) {
		Reg d = gpOf(in.defs[0]);
		I64 v = in.uses[0].imm;
		if((U64)v <= 0xFFFFFFFFull) {
			a->emit(Mn::Mov, r32(d), imm(v));
		} else if(v == (I64)(I32)v) {
			a->emit(Mn::Mov, r64(d), imm(v));
		} else {
			a->emit(Mn::Movabs, r64(d), imm(v));
		}
	}

	void X86EncodePass::emitStackAlloc(const MachineInstr& in) {
		readGp(in.uses[0], R10);
		a->emit(Mn::Movabs, r64(R11), imm(-16));
		a->emit(Mn::Add, r64(R10), imm(15));
		a->emit(Mn::And, r64(R10), r64(R11));
		a->emit(Mn::Sub, r64(RSP), r64(R10));
		a->emit(Mn::And, r64(RSP), r64(R11));
		a->emit(Mn::Mov, r64(gpOf(in.defs[0])), r64(RSP));
	}

	// buf[0] = rbp, buf[1] = resume address, buf[2] = rsp
	void X86EncodePass::emitSetJmp(const MachineInstr& in) {
		Reg buf = gpOf(in.uses[0]);
		U32 leaAt = a->emitPatchable(Mn::Lea, r64(R10), ripMem());
		store({buf, 0}, RBP, 8);
		store({buf, 8}, R10, 8);
		store({buf, 16}, RSP, 8);
		a->emit(Mn::Mov, r32(RAX), imm(0));
		U32 done = a->emitPatchable(Mn::Jmp, rel32());
		a->patchRel32(leaAt, a->here()); // resume label
		a->emit(Mn::Mov, r32(RAX), imm(1));
		a->patchRel32(done, a->here());
	}

	void X86EncodePass::emitLongJmp(const MachineInstr& in) {
		Reg buf = gpOf(in.uses[0]);
		load(R10, {buf, 8}, 8, false); // read the resume address before rsp moves
		load(RBP, {buf, 0}, 8, false);
		load(RSP, {buf, 16}, 8, false);
		a->emit(Mn::Jmp, r64(R10));
	}

	void X86EncodePass::emitStore(const MachineInstr& in) {
		const MachineOperand& src = in.uses[1];
		Mem mem = memOf(in, 2);
		assert((!in.uses[0].isFrameSlot() || src.width == 8) && "a slot store moves 8 bytes");
		if(!src.isImm()) return store(mem, gpOf(src), src.width);
		// narrow stores take the low imm bytes sign-extended, a qword one an imm32
		I64 value = signExtend(src.imm, 8 * src.width);
		a->emit(Mn::Mov, ptr(mem, src.width), imm(value));
	}

	void X86EncodePass::emitFLoad(const MachineInstr& in) {
		const MachineOperand& d = in.defs[0];
		const MachineOperand& addr = in.uses[0];
		if(addr.kind == MachineOperand::Kind::Sym)
			return a->emit(xmmMove(d.width), xmm(xmmOf(d)), ripSym(addr.sym(), d.width));
		loadXmm(xmmOf(d), memOf(in, 1), d.width);
	}

	void X86EncodePass::emitAlu(const MachineInstr& in, Mn mn, U32 width) {
		assert((in.defs.empty() ||
						(in.defs[0].phys == in.uses[0].phys && in.defs[0].width == in.uses[0].width)) &&
					 "alu def is tied to use 0");
		Operand dst = gp(gpOf(in.uses[0]), width);
		if(in.uses.size() == 1) return a->emit(mn, dst);
		const MachineOperand& src = in.uses[1];
		if(src.isImm()) return a->emit(mn, dst, imm((I32)src.imm));
		static_assert(mnDistance(Mn::Shl, Mn::Sar) == 2, "shl, shr, sar");
		if(mn >= Mn::Shl && mn <= Mn::Sar)
			return a->emit(mn, dst, r8(gpOf(src))); // the count sits in cl
		a->emit(mn, dst, gp(gpOf(src), width));
	}

	void X86EncodePass::emitDiv(Mn divide, U32 width) {
		if(divide == Mn::Idiv)
			a->emit(width == 8 ? Mn::Cqo : Mn::Cdq);
		else
			a->emit(Mn::Xor, r64(RDX), r64(RDX));
		a->emit(divide, gp(RCX, width));
	}

	void X86EncodePass::emitExtBits(const MachineInstr& in, B32 sign) {
		U32 bits = (U32)in.imm;
		if(bits == 0 || bits >= 64) return;
		Reg d = gpOf(in.defs[0]);
		Reg s = gpOf(in.uses[0]);
		if(sign && bits == 32) return a->emit(Mn::Movsxd, r64(d), r32(s));
		if(bits == 8 || bits == 16) {
			Operand dst = sign ? r64(d) : r32(d);
			return a->emit(sign ? Mn::Movsx : Mn::Movzx, dst, gp(s, bits / 8));
		}
		if(bits == 32) return a->emit(Mn::Mov, r32(d), r32(s)); // a 32-bit move zero-extends
		assert(d == s && "shl, sar and and extensions are tied");
		if(sign) {
			a->emit(Mn::Shl, r64(d), imm(64 - bits));
			return a->emit(Mn::Sar, r64(d), imm(64 - bits));
		}
		if(bits < 32) return a->emit(Mn::And, r64(d), imm(((U32)1 << bits) - 1));
		a->emit(Mn::Movabs, r64(R11), imm(((U64)1 << bits) - 1));
		a->emit(Mn::And, r64(d), r64(R11));
	}

	void X86EncodePass::testReg(const MachineOperand& o) {
		Operand r = gp(gpOf(o), o.width == 8 ? 8 : 4);
		a->emit(Mn::Test, r, r);
	}

	void X86EncodePass::setccExt(U8 cc, Reg d) {
		a->emit(setcc(cc), r8(d));
		a->emit(Mn::Movzx, r64(d), r8(d));
	}

	U8 X86EncodePass::laneSel(U32 lane, U32 esz) {
		if(esz == 4) return (U8)(lane | (lane << 2) | (lane << 4) | (lane << 6));
		U32 lo = 2 * lane;
		return (U8)(lo | ((lo + 1) << 2) | (lo << 4) | ((lo + 1) << 6));
	}

	void X86EncodePass::pshufd(U32 d, U32 s, U8 sel) {
		a->emit(Mn::Pshufd, xmm(d), xmm(s), imm(sel));
	}

	void X86EncodePass::emitVSplat(const MachineInstr& in) {
		U32 d = xmmOf(in.defs[0]);
		U32 esz = (U32)in.imm;
		if(!in.imm2) // the lane sits in an xmm
			return pshufd(d, xmmOf(in.uses[0]), laneSel(0, esz));
		U32 gpWidth = esz == 8 ? 8 : 4;
		Mn gpToXmm = esz == 8 ? Mn::Movq : Mn::Movd;
		a->emit(gpToXmm, xmm(d), gp(gpOf(in.uses[0]), gpWidth));
		pshufd(d, d, laneSel(0, esz));
	}

	void X86EncodePass::emitVExtract(const MachineInstr& in) {
		U32 lane = (U32)in.imm;
		U32 esz = (U32)((U64)in.imm2 >> 1);
		U32 src = xmmOf(in.uses[0]);
		if((in.imm2 & 1) == 0) return pshufd(xmmOf(in.defs[0]), src, laneSel(lane, esz));
		Reg d = gpOf(in.defs[0]);
		U32 gpWidth = esz == 8 ? 8 : 4;
		Mn xmmToGp = esz == 8 ? Mn::Movq : Mn::Movd;
		if(lane == 0) return a->emit(xmmToGp, gp(d, gpWidth), xmm(src));
		storeXmm(src, {RBP, fl->vecScratch}, 16);
		load(d, {RBP, fl->vecScratch + (I32)(lane * esz)}, esz, true);
	}

	void X86EncodePass::copyXmm(U32 d, U32 s) {
		if(d != s) a->emit(Mn::Movaps, xmm(d), xmm(s));
	}

	void X86EncodePass::emitFSign(const MachineInstr& in, B32 abs) {
		U32 laneBits = 8 * (U32)in.imm;
		Mn shl = laneShift(Mn::Psllw, laneBits);
		U32 d = xmmOf(in.defs[0]);
		U32 s = xmmOf(in.uses[0]);
		if(abs) {
			copyXmm(d, s);
			a->emit(shl, xmm(d), imm(1));
			return a->emit(laneShift(Mn::Psrlw, laneBits), xmm(d), imm(1));
		}
		U32 z = conv->sseVolatileCount - 1; // top volatile xmm is encoder scratch
		// flip the sign bit, 0-x would turn -0.0 into +0.0 and quiet a NaN
		a->emit(Mn::Pcmpeqd, xmm(z), xmm(z));
		a->emit(shl, xmm(z), imm(laneBits - 1));
		copyXmm(d, s);
		a->emit(Mn::Pxor, xmm(d), xmm(z));
	}

	void X86EncodePass::emitFCmpFlags(const MachineInstr& in) {
		U32 s = in.imm2 != 0;
		Mn mn = in.uses[0].width == 8 ? Mn::Ucomisd : Mn::Ucomiss;
		a->emit(mn, xmm(xmmOf(in.uses[s])), xmm(xmmOf(in.uses[1 - s])));
	}

	void X86EncodePass::fldSlot(const MachineOperand& o) { a->emit(Mn::Fld, tword({RBP, o.slot})); }
	void X86EncodePass::fstpSlot(const MachineOperand& o) { a->emit(Mn::Fstp, tword({RBP, o.slot})); }

	void X86EncodePass::emitX87StoreMem(const MachineInstr& in) {
		if(in.imm == -1) return fstpSlot(in.defs[0]);
		if(in.imm == -2) return a->emit(Mn::Fstp);
		fldSlot(in.uses[1]);
		a->emit(Mn::Fstp, tword({gpOf(in.uses[0]), 0}));
	}

	// fistp under a round-toward-zero control word
	void X86EncodePass::emitX87ToInt(const MachineInstr& in) {
		fldSlot(in.uses[0]);
		a->emit(Mn::Fnstcw, word({RBP, fl->ldScratch + 8}));
		load(R10, {RBP, fl->ldScratch + 8}, 2, false);
		a->emit(Mn::Movabs, r64(R11), imm(0x0c00));
		a->emit(Mn::Or, r64(R10), r64(R11));
		store({RBP, fl->ldScratch + 10}, R10, 2);
		a->emit(Mn::Fldcw, word({RBP, fl->ldScratch + 10}));
		a->emit(Mn::Fistp, qword({RBP, fl->ldScratch}));
		a->emit(Mn::Fldcw, word({RBP, fl->ldScratch + 8}));
		load(gpOf(in.defs[0]), {RBP, fl->ldScratch}, 8, false);
	}

	void X86EncodePass::emitX87FromSse(const MachineInstr& in) {
		if(in.imm == detail::kX87MemBits) {
			fldSlot(in.uses[0]);
		} else {
			storeXmm(xmmOf(in.uses[0]), {RBP, fl->ldScratch}, (U32)in.imm);
			a->emit(Mn::Fld, ptr({RBP, fl->ldScratch}, (U32)in.imm));
		}
		fstpSlot(in.defs[0]);
	}

	void X86EncodePass::emitX87Arith(const MachineInstr& in) {
		static constexpr Mn kArith[] = {Mn::Faddp, Mn::Fsubp, Mn::Fmulp, Mn::Fdivp, Mn::Fchs};
		static_assert((U32)X86Op::X87Neg - (U32)X86Op::X87Add + 1 == std::size(kArith),
									"X87Add..X87Neg");
		for(const MachineOperand& slot : in.uses) fldSlot(slot);
		a->emit(kArith[(U32)in.op - (U32)X86Op::X87Add]);
		fstpSlot(in.defs[0]);
	}

	void X86EncodePass::emitX87Cmp(const MachineInstr& in) {
		U32 s = in.imm2 != 0;
		fldSlot(in.uses[1 - s]); // -> st(1)
		fldSlot(in.uses[s]);		 // -> st(0)
		a->emit(Mn::Fucomip);
		a->emit(Mn::Fstp);
		setccExt((U8)in.imm, gpOf(in.defs[0]));
	}
} // namespace rat
