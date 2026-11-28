// encodes every form of kForms with sample operands and compares with the golden file
#include "x86/x86_asm.h"

#include <cstdio>
#include <fstream>
#include <iostream>

using namespace rat;
using namespace rat::x86;

namespace detail {
	String gpName(U32 reg, U32 width) {
		static constexpr const C8* kLow[] = {"ax", "cx", "dx", "bx", "sp", "bp", "si", "di"};
		static constexpr const C8* kByte[] = {"al", "cl", "dl", "bl", "spl", "bpl", "sil", "dil"};
		static constexpr const C8* kHighSuffix[] = {"", "b", "w", "", "d", "", "", "", ""};
		if(reg >= 8)
			return "r" + std::to_string(reg) + kHighSuffix[width];
		if(width == 1)
			return kByte[reg];
		if(width == 2)
			return kLow[reg];
		return (width == 4 ? "e" : "r") + String(kLow[reg]);
	}

	String hexText(I64 v) {
		U64 magnitude = v < 0 ? 0 - (U64)v : (U64)v;
		C8 text[24];
		std::snprintf(text, sizeof text, "%s0x%llx", v < 0 ? "-" : "", (unsigned long long)magnitude);
		return text;
	}

	const C8* sizeText(U32 width) {
		switch(width) {
		case 1:
			return "BYTE PTR ";
		case 2:
			return "WORD PTR ";
		case 4:
			return "DWORD PTR ";
		case 8:
			return "QWORD PTR ";
		case 10:
			return "TBYTE PTR ";
		case 16:
			return "XMMWORD PTR ";
		default:
			return "";
		}
	}

	String memText(const Operand& o) {
		const Mem& m = o.mem;
		String text = sizeText(o.width) + String(m.rip ? "[rip" : "[" + gpName(m.base, 8));
		if(m.index != RSP)
			text += "+" + gpName(m.index, 8) + "*" + std::to_string(1u << m.scaleLog2);
		if(o.symbol)
			text += "+" + *o.symbol;
		else if(m.disp < 0)
			text += hexText(m.disp);
		else if(m.disp || m.rip)
			text += "+" + hexText(m.disp);
		return text + "]";
	}

	// GNU Intel syntax, like objdump -M intel
	String operandText(const Operand& o) {
		switch(o.kind) {
		case OperandKind::Gp:
			return gpName(o.reg, o.width);
		case OperandKind::Xmm:
			return "xmm" + std::to_string(o.reg);
		case OperandKind::Mem:
			return memText(o);
		case OperandKind::Imm:
			return hexText(o.value);
		case OperandKind::Rel:
			return o.symbol ? *o.symbol : "rel32";
		default:
			return "";
		}
	}

	// a register per slot, so each lands in a distinct field
	constexpr Reg kLowRegs[] = {RDX, RSI, RBX};
	constexpr Reg kHighRegs[] = {R9, R10, R11};

	U32 specWidth(OperandSpec spec) {
		switch(spec) {
		case OperandSpec::Reg8:
		case OperandSpec::Rm8:
		case OperandSpec::M8:
			return 1;
		case OperandSpec::Reg16:
		case OperandSpec::Rm16:
		case OperandSpec::M16:
			return 2;
		case OperandSpec::Reg32:
		case OperandSpec::Rm32:
		case OperandSpec::M32:
		case OperandSpec::XmmM32:
			return 4;
		case OperandSpec::Reg64:
		case OperandSpec::Rm64:
		case OperandSpec::M64:
		case OperandSpec::XmmM64:
			return 8;
		case OperandSpec::M80:
			return 10;
		case OperandSpec::XmmM128:
			return 16;
		default:
			return 0;
		}
	}

	Operand sampleImm(OperandSpec spec, B32 high) {
		switch(spec) {
		case OperandSpec::Imm16:
			return imm(high ? 0x7fff : 0x1234);
		case OperandSpec::Imm32:
		case OperandSpec::Simm32:
			return imm(high ? 0x7fffffff : 0x12345678);
		case OperandSpec::Imm64:
			return imm(high ? 0x7fffffffffffffff : 0x123456789abcdef0);
		default:
			return imm(high ? 0x7f : 0x12);
		}
	}

	// high picks r9.. and [r12+r13*4+0x100], memRm puts the r/m slots in memory
	Operand sample(OperandSpec spec, U32 slot, B32 high, B32 memRm) {
		Reg reg = high ? kHighRegs[slot] : kLowRegs[slot];
		Mem mem = high ? indexedMem(R12, R13, 2, 0x100) : Mem{RBP, -8};
		U32 width = specWidth(spec);
		switch(spec) {
		case OperandSpec::Reg8:
		case OperandSpec::Reg16:
		case OperandSpec::Reg32:
		case OperandSpec::Reg64:
			return gp(reg, width);
		case OperandSpec::Rm8:
		case OperandSpec::Rm16:
		case OperandSpec::Rm32:
		case OperandSpec::Rm64:
			return memRm ? ptr(mem, width) : gp(reg, width);
		case OperandSpec::Xmm:
			return xmm(reg);
		case OperandSpec::XmmM32:
		case OperandSpec::XmmM64:
		case OperandSpec::XmmM128:
			return memRm ? ptr(mem, width) : xmm(reg);
		case OperandSpec::Rel32:
			return rel32();
		case OperandSpec::Cl:
			return r8(RCX);
		case OperandSpec::Xmm0:
			return xmm(0);
		case OperandSpec::MAny:
		case OperandSpec::M8:
		case OperandSpec::M16:
		case OperandSpec::M32:
		case OperandSpec::M64:
		case OperandSpec::M80:
			return ptr(mem, width);
		case OperandSpec::None:
			return {};
		default:
			return sampleImm(spec, high);
		}
	}

	String instrText(Mn mn, const Operand* const ops[3]) {
		String text = mnName(mn);
		for(U32 i = 0; i < 3 && ops[i]->kind != OperandKind::None; ++i)
			text += (i ? "," : " ") + operandText(*ops[i]);
		return text;
	}

	// hex bytes, a tab, the Intel text and the relocs, or no form and the text
	String encodeLine(Mn mn,
										const Operand& op0 = kNoOperand,
										const Operand& op1 = kNoOperand,
										const Operand& op2 = kNoOperand) {
		const Operand* ops[3] = {&op0, &op1, &op2};
		String text = instrText(mn, ops);
		if(!formFor(mn, ops))
			return "no form\t" + text;
		List<U8> code;
		List<AsmReloc> relocs;
		Asm a(code, relocs);
		a.emit(mn, op0, op1, op2);
		String line;
		C8 hex[4];
		for(U8 byte : code) {
			std::snprintf(hex, sizeof hex, "%02x ", byte);
			line += hex;
		}
		line.back() = '\t';
		line += text;
		for(const AsmReloc& r : relocs) {
			const C8* kindText = r.kind == RelocKind::Pc32 ? "pc32 " : "plt32 ";
			line += " # " + String(kindText) + std::to_string(r.addend);
		}
		return line;
	}

	String formLine(const Form& form, B32 high, B32 memRm) {
		Operand ops[3];
		for(U32 i = 0; i < 3; ++i)
			ops[i] = sample(form.specs[i], i, high, memRm);
		return encodeLine(form.mnemonic, ops[0], ops[1], ops[2]);
	}

	void addExtraLines(List<String>& lines) {
		static const String kSym = "sym";
		lines.push_back(encodeLine(Mn::Lea, r64(RCX), ripMem()));
		lines.push_back(encodeLine(Mn::Lea, r64(RAX), ripSym(kSym)));
		lines.push_back(encodeLine(Mn::Cmp, ripSym(kSym, 4), imm(0x12)));
		lines.push_back(encodeLine(Mn::Movss, xmm(1), ripSym(kSym, 4)));
		lines.push_back(encodeLine(Mn::Call, relSym(kSym)));
		lines.push_back(encodeLine(Mn::Mov, r32(RAX), dword({RSP, 0})));
		lines.push_back(encodeLine(Mn::Mov, r64(RAX), qword({RBP, 0})));
		lines.push_back(encodeLine(Mn::Mov, r64(RAX), qword({R13, 0})));
		lines.push_back(encodeLine(Mn::Mov, r64(R8), qword({R12, 0x12345})));
		lines.push_back(encodeLine(Mn::Mov, r64(RAX), qword(indexedMem(RSP, RBP, 3, -0x80))));
		lines.push_back(encodeLine(Mn::Add, r64(RAX), imm(127)));
		lines.push_back(encodeLine(Mn::Add, r64(RAX), imm(128)));
		lines.push_back(encodeLine(Mn::Add, r64(RAX), imm(-128)));
		lines.push_back(encodeLine(Mn::Add, r64(RAX), imm(-129)));
		lines.push_back(encodeLine(Mn::Imul, r64(RAX), r64(RCX), imm(-3)));
		lines.push_back(encodeLine(Mn::Or, dword({RSP, 0}), imm(0)));
		lines.push_back(encodeLine(Mn::Mov, r32(RAX), imm(0xffffffff)));
		lines.push_back(encodeLine(Mn::Mov, r64(RAX), imm(-1)));
		lines.push_back(encodeLine(Mn::Movabs, r64(R11), imm(-16)));
		lines.push_back(encodeLine(Mn::Mov, word({RBX, 0}), imm(-1)));
		lines.push_back(encodeLine(Mn::Mov, byte({RAX, 0}), r8(RDI)));
		lines.push_back(encodeLine(setcc(CC_E), r8(RSP)));
		lines.push_back(encodeLine(Mn::Mov, r64(RAX), imm(0x80000000)));
		lines.push_back(encodeLine(Mn::Add, r64(RAX), imm(0x80000000)));
		lines.push_back(encodeLine(Mn::Shl, r32(RAX), r8(RDX)));
		lines.push_back(encodeLine(Mn::Mov, r32(RAX), ptr({RBX, 0})));
		lines.push_back(encodeLine(Mn::Mov, r32(RAX), r64(RCX)));
		lines.push_back(encodeLine(Mn::Movd, xmm(1), r64(RCX)));
	}

	List<String> goldenLines() {
		List<String> lines;
		Set<String> seen;
		for(U32 mn = 0; mn < kMnCount; ++mn) {
			auto [begin, end] = formsOf((Mn)mn);
			for(const Form* form = begin; form != end; ++form)
				for(U32 variant = 0; variant < 4; ++variant) {
					String line = formLine(*form, variant >> 1, variant & 1);
					if(seen.insert(line).second)
						lines.push_back(line);
				}
		}
		addExtraLines(lines);
		return lines;
	}

	List<String> readLines(const String& path) {
		List<String> lines;
		std::ifstream in(path);
		for(String line; std::getline(in, line);)
			lines.push_back(line);
		return lines;
	}

	I32 compare(const List<String>& actual, const String& path) {
		List<String> expect = readLines(path);
		if(actual == expect) {
			std::cout << "PASS  asm/forms\n";
			return 0;
		}
		std::cout << "FAIL  asm/forms, differs from " << path << ", -p prints the new lines\n";
		U32 shown = 0;
		for(U32 i = 0; i < std::max(actual.size(), expect.size()) && shown < 10; ++i) {
			const String& want = i < expect.size() ? expect[i] : "";
			const String& got = i < actual.size() ? actual[i] : "";
			if(want == got)
				continue;
			std::cout << "    line " << i + 1 << "\n      want " << want << "\n      got  " << got
								<< "\n";
			++shown;
		}
		return 1;
	}
} // namespace detail

// asm-test [-p], -p prints the lines instead of comparing
I32 main(I32 argc, char** argv) {
	B32 print = argc > 1 && String(argv[1]) == "-p";
	List<String> lines = ::detail::goldenLines();
	if(!print)
		return ::detail::compare(lines, "src/asm/test/forms.golden");
	for(const String& line : lines)
		std::cout << line << "\n";
	return 0;
}
