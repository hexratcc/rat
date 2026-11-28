#ifndef RAT_ASM_X86MNEMONIC_H
#define RAT_ASM_X86MNEMONIC_H

#include "core.h"

// In kForms order
// clang-format off
#define RAT_X86_MNEMONICS(X) \
	X(Push) X(Pop) X(Movsxd) X(Mov) X(Lea) X(Movabs) X(Movzx) X(Movsx) \
	X(Add) X(Or) X(And) X(Sub) X(Xor) X(Cmp) X(Test) \
	X(Imul) X(Neg) X(Not) X(Div) X(Idiv) X(Cdq) X(Cqo) \
	X(Rol) X(Ror) X(Shl) X(Shr) X(Sar) \
	X(Bsf) X(Bsr) X(Bswap) \
	X(Jmp) X(Call) X(Ret) X(Leave) X(Ud2) X(RepMovsq) \
	X(Jo) X(Jno) X(Jb) X(Jae) X(Je) X(Jne) X(Jbe) X(Ja) \
	X(Js) X(Jns) X(Jp) X(Jnp) X(Jl) X(Jge) X(Jle) X(Jg) \
	X(Seto) X(Setno) X(Setb) X(Setae) X(Sete) X(Setne) X(Setbe) X(Seta) \
	X(Sets) X(Setns) X(Setp) X(Setnp) X(Setl) X(Setge) X(Setle) X(Setg) \
	X(Cmovo) X(Cmovno) X(Cmovb) X(Cmovae) X(Cmove) X(Cmovne) X(Cmovbe) X(Cmova) \
	X(Cmovs) X(Cmovns) X(Cmovp) X(Cmovnp) X(Cmovl) X(Cmovge) X(Cmovle) X(Cmovg) \
	X(Prefetchnta) X(Prefetcht0) X(Prefetcht1) X(Prefetcht2) \
	X(Fld) X(Fild) X(Fstp) X(Fistp) X(Fnstcw) X(Fldcw) X(Fchs) \
	X(Faddp) X(Fsubp) X(Fmulp) X(Fdivp) X(Fucomip) \
	X(Movss) X(Movsd) X(Movups) X(Movaps) X(Movd) X(Movq) X(Movlhps) \
	X(Addps) X(Addpd) X(Addss) X(Addsd) X(Subps) X(Subpd) X(Subss) X(Subsd) \
	X(Mulps) X(Mulpd) X(Mulss) X(Mulsd) \
	X(Divps) X(Divpd) X(Divss) X(Divsd) X(Minps) X(Minpd) X(Minss) X(Minsd) \
	X(Maxps) X(Maxpd) X(Maxss) X(Maxsd) \
	X(Sqrtps) X(Sqrtpd) X(Sqrtss) X(Sqrtsd) \
	X(Cmpps) X(Cmppd) X(Ucomiss) X(Ucomisd) X(Addsubps) X(Addsubpd) \
	X(Shufps) X(Pshufd) X(Pshufb) X(Insertps) X(Pinsrd) X(Pinsrq) X(Blendps) X(Blendvps) X(Blendvpd) \
	X(Cvtss2sd) X(Cvtsd2ss) X(Cvtps2pd) X(Cvtpd2ps) \
	X(Cvtdq2pd) X(Cvtdq2ps) X(Cvttpd2dq) X(Cvttps2dq) \
	X(Cvtsi2ss) X(Cvtsi2sd) X(Cvttss2si) X(Cvttsd2si) \
	X(Paddb) X(Paddw) X(Paddd) X(Paddq) X(Psubb) X(Psubw) X(Psubd) X(Psubq) \
	X(Pmullw) X(Pmulld) X(Pand) X(Por) X(Pxor) \
	X(Pcmpeqd) X(Pcmpeqq) X(Pcmpgtd) X(Pminsd) X(Pminud) X(Pmaxsd) X(Pmaxud) \
	X(Pmovsxbd) X(Pmovsxwd) X(Pmovsxwq) X(Pmovsxdq) X(Pmovzxbd) X(Pmovzxwd) X(Pmovzxwq) X(Pmovzxdq) \
	X(Psllw) X(Pslld) X(Psllq) X(Psrlw) X(Psrld) X(Psrlq) X(Psraw) X(Psrad)
// clang-format on

namespace rat::x86 {
	enum class Mn : U16 {
#define RAT_X86_ENUM(name) name,
		RAT_X86_MNEMONICS(RAT_X86_ENUM)
#undef RAT_X86_ENUM
	};

#define RAT_X86_COUNT(name) +1
	constexpr U32 kMnCount = 0 RAT_X86_MNEMONICS(RAT_X86_COUNT);
#undef RAT_X86_COUNT

	constexpr U32 mnDistance(Mn from, Mn to) { return (U32)to - (U32)from; }

	// the family helpers in x86_asm.h index by these offsets
	static_assert(mnDistance(Mn::Jo, Mn::Jg) == 15, "jcc by cc nibble");
	static_assert(mnDistance(Mn::Seto, Mn::Setg) == 15, "setcc by cc nibble");
	static_assert(mnDistance(Mn::Cmovo, Mn::Cmovg) == 15, "cmovcc by cc nibble");
	static_assert(mnDistance(Mn::Prefetchnta, Mn::Prefetcht2) == 3, "prefetch by hint");
	static_assert(mnDistance(Mn::Addps, Mn::Sqrtsd) == 27, "fp families of ps pd ss sd");
	static_assert(mnDistance(Mn::Psllw, Mn::Psrad) == 7, "vector shifts of w d q lanes");
	static_assert(mnDistance(Mn::Cvtss2sd, Mn::Cvtsd2ss) == 1, "cvt ss then sd");
	static_assert(mnDistance(Mn::Cvtsi2ss, Mn::Cvtsi2sd) == 1, "cvt ss then sd");
	static_assert(mnDistance(Mn::Cvttss2si, Mn::Cvttsd2si) == 1, "cvt ss then sd");
	static_assert(mnDistance(Mn::Pmovsxbd, Mn::Pmovzxbd) == 4, "pmovzx follow pmovsx");
} // namespace rat::x86

#endif
