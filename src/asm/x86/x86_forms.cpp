#include "x86/x86_forms.h"

#include "x86/x86_asm.h"

#include <array>
#include <cctype>

namespace rat::detail {
	using namespace x86;

	constexpr OperandSpec Reg8 = OperandSpec::Reg8, Reg16 = OperandSpec::Reg16;
	constexpr OperandSpec Reg32 = OperandSpec::Reg32, Reg64 = OperandSpec::Reg64;
	constexpr OperandSpec Rm8 = OperandSpec::Rm8, Rm16 = OperandSpec::Rm16;
	constexpr OperandSpec Rm32 = OperandSpec::Rm32, Rm64 = OperandSpec::Rm64;
	constexpr OperandSpec MAny = OperandSpec::MAny, M8 = OperandSpec::M8, M16 = OperandSpec::M16;
	constexpr OperandSpec M32 = OperandSpec::M32, M64 = OperandSpec::M64, M80 = OperandSpec::M80;
	constexpr OperandSpec Xmm = OperandSpec::Xmm, XmmM32 = OperandSpec::XmmM32;
	constexpr OperandSpec XmmM64 = OperandSpec::XmmM64, XmmM128 = OperandSpec::XmmM128;
	constexpr OperandSpec Imm8 = OperandSpec::Imm8, Simm8 = OperandSpec::Simm8;
	constexpr OperandSpec Imm16 = OperandSpec::Imm16, Imm32 = OperandSpec::Imm32;
	constexpr OperandSpec Simm32 = OperandSpec::Simm32, Imm64 = OperandSpec::Imm64;
	constexpr OperandSpec Rel32 = OperandSpec::Rel32, Cl = OperandSpec::Cl;
	constexpr OperandSpec Xmm0 = OperandSpec::Xmm0;
	// SDM Op/En column, a letter per operand. M modrm.rm, R modrm.reg, O low opcode bits,
	// I imm, D rel32, C cl, 0 xmm0
	constexpr OpEn ZO{3, 3, 3, 3}, O{0, 3, 3, 3}, OI{0, 3, 3, 1}, D{3, 3, 3, 0};
	constexpr OpEn M{3, 3, 0, 3}, MI{3, 3, 0, 1}, MC{3, 3, 0, 3}, MR{3, 1, 0, 3};
	constexpr OpEn RM{3, 0, 1, 3}, RMI{3, 0, 1, 2}, RM0{3, 0, 1, 3};

	constexpr Form kForms[] = {
#include "x86/x86_forms.inc"
	};

	constexpr std::array<U16, kMnCount + 1> indexForms() {
		std::array<U16, kMnCount + 1> index{};
		U32 row = 0;
		for(U32 mn = 0; mn <= kMnCount; ++mn) {
			index[mn] = (U16)row;
			while(row < std::size(kForms) && (U32)kForms[row].mnemonic == mn)
				++row;
		}
		return index;
	}

	constexpr std::array<U16, kMnCount + 1> kFormIndex = indexForms();

	constexpr B32 everyMnHasForms() {
		for(U32 mn = 0; mn < kMnCount; ++mn)
			if(kFormIndex[mn] == kFormIndex[mn + 1])
				return false;
		return kFormIndex[kMnCount] == std::size(kForms);
	}
	static_assert(everyMnHasForms(), "kForms rows grouped in Mn order, each Mn has some");

	constexpr U32 specBit(OperandSpec spec) { return 1u << (U32)spec; }
	static_assert((U32)OperandSpec::Xmm0 < 32, "a fit mask bit per spec");

	U32 gpFits(const Operand& o) {
		switch(o.width) {
		case 1:
			return specBit(Reg8) | specBit(Rm8) | (o.reg == RCX ? specBit(Cl) : 0);
		case 2:
			return specBit(Reg16) | specBit(Rm16);
		case 4:
			return specBit(Reg32) | specBit(Rm32);
		case 8:
			return specBit(Reg64) | specBit(Rm64);
		default:
			return 0;
		}
	}

	U32 memFits(const Operand& o) {
		switch(o.width) {
		case 1:
			return specBit(MAny) | specBit(Rm8) | specBit(M8);
		case 2:
			return specBit(MAny) | specBit(Rm16) | specBit(M16);
		case 4:
			return specBit(MAny) | specBit(Rm32) | specBit(M32) | specBit(XmmM32);
		case 8:
			return specBit(MAny) | specBit(Rm64) | specBit(M64) | specBit(XmmM64);
		case 10:
			return specBit(MAny) | specBit(M80);
		case 16:
			return specBit(MAny) | specBit(XmmM128);
		default:
			return specBit(MAny);
		}
	}

	U32 immFits(I64 value) {
		U32 fits = specBit(Imm64);
		if(value >= INT32_MIN && value <= (I64)UINT32_MAX)
			fits |= specBit(Imm32);
		if(value == (I32)value)
			fits |= specBit(Simm32);
		if(value >= -32768 && value <= 65535)
			fits |= specBit(Imm16);
		if(value >= -128 && value <= 255)
			fits |= specBit(Imm8);
		if(value >= -128 && value <= 127)
			fits |= specBit(Simm8);
		return fits;
	}

	U32 immSize(OperandSpec spec) {
		switch(spec) {
		case Imm8:
		case Simm8:
			return 1;
		case Imm16:
			return 2;
		case Imm32:
		case Simm32:
		case Rel32:
			return 4;
		case Imm64:
			return 8;
		default:
			return 0;
		}
	}

	U32 fitMask(const Operand& o) {
		switch(o.kind) {
		case OperandKind::Gp:
			return gpFits(o);
		case OperandKind::Xmm:
			return specBit(Xmm) | specBit(XmmM32) | specBit(XmmM64) | specBit(XmmM128) |
						 (o.reg ? 0 : specBit(Xmm0));
		case OperandKind::Mem:
			return memFits(o);
		case OperandKind::Imm:
			return immFits(o.value);
		case OperandKind::Rel:
			return specBit(Rel32);
		default:
			return specBit(OperandSpec::None);
		}
	}
} // namespace rat::detail

namespace rat::x86 {
	Pair<const Form*, const Form*> formsOf(Mn mn) {
		U32 begin = detail::kFormIndex[(U32)mn];
		U32 end = detail::kFormIndex[(U32)mn + 1];
		return {detail::kForms + begin, detail::kForms + end};
	}

	const Form* formFor(Mn mn, const Operand* const ops[3]) {
		U32 fits0 = detail::fitMask(*ops[0]);
		U32 fits1 = detail::fitMask(*ops[1]);
		U32 fits2 = detail::fitMask(*ops[2]);
		auto [begin, end] = formsOf(mn);
		for(const Form* form = begin; form != end; ++form)
			if(fits0 & detail::specBit(form->specs[0]) && fits1 & detail::specBit(form->specs[1]) &&
				 fits2 & detail::specBit(form->specs[2]))
				return form;
		return nullptr;
	}

	String mnName(Mn mn) {
		static constexpr const C8* kNames[] = {
#define RAT_X86_NAME(name) #name,
				RAT_X86_MNEMONICS(RAT_X86_NAME)
#undef RAT_X86_NAME
		};
		String name = kNames[(U32)mn];
		for(C8& c : name)
			c = (C8)std::tolower((U8)c);
		return name;
	}
} // namespace rat::x86
