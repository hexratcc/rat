#include "x86/x86_asm.h"

#include "byte_io.h"

namespace rat::x86 {
	Mem indexedMem(Reg base, Reg index, U32 scaleLog2, I32 disp) {
		assert(index != RSP && "rsp can not index");
		return {base, disp, index, (U8)scaleLog2};
	}

	Operand gp(Reg r, U32 width) { return {OperandKind::Gp, (U8)width, (U8)r}; }
	Operand r8(Reg r) { return gp(r, 1); }
	Operand r32(Reg r) { return gp(r, 4); }
	Operand r64(Reg r) { return gp(r, 8); }
	Operand xmm(U32 n) { return {OperandKind::Xmm, 16, (U8)n}; }
	Operand imm(I64 value) { return {OperandKind::Imm, 0, 0, {}, value}; }
	Operand ptr(const Mem& mem, U32 width) { return {OperandKind::Mem, (U8)width, 0, mem}; }
	Operand byte(const Mem& mem) { return ptr(mem, 1); }
	Operand word(const Mem& mem) { return ptr(mem, 2); }
	Operand dword(const Mem& mem) { return ptr(mem, 4); }
	Operand qword(const Mem& mem) { return ptr(mem, 8); }
	Operand tword(const Mem& mem) { return ptr(mem, 10); }

	Operand ripMem(U32 width) {
		Mem mem{};
		mem.rip = true;
		return ptr(mem, width);
	}

	Operand ripSym(const String& sym, U32 width) {
		Operand o = ripMem(width);
		o.symbol = &sym;
		return o;
	}

	Operand rel32() { return {OperandKind::Rel, 4}; }
	Operand relSym(const String& sym) { return {OperandKind::Rel, 4, 0, {}, 0, &sym}; }

	U32 Asm::here() const { return (U32)code.size(); }
	void Asm::b(U8 v) { code.push_back(v); }
	void Asm::d32(U32 v) { le::put32(code, v); }

	// the recommended nop forms of 1 to 9 bytes (Intel SDM, NOP)
	void Asm::alignNop(U32 a) {
		static constexpr U8 kNop[9][9] = {
				{0x90},
				{0x66, 0x90},
				{0x0f, 0x1f, 0x00},
				{0x0f, 0x1f, 0x40, 0x00},
				{0x0f, 0x1f, 0x44, 0x00, 0x00},
				{0x66, 0x0f, 0x1f, 0x44, 0x00, 0x00},
				{0x0f, 0x1f, 0x80, 0x00, 0x00, 0x00, 0x00},
				{0x0f, 0x1f, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00},
				{0x66, 0x0f, 0x1f, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00},
		};
		U32 pad = (a - here() % a) % a;
		while(pad) {
			U32 len = std::min(pad, 9u);
			code.insert(code.end(), kNop[len - 1], kNop[len - 1] + len);
			pad -= len;
		}
	}

	void Asm::emit(Mn mn, const Operand& op0, const Operand& op1, const Operand& op2) {
		const Operand* ops[4] = {&op0, &op1, &op2, &kNoOperand};
		const Form* form = formFor(mn, ops);
		assert(form && "no form of the mnemonic takes these operands");
		encode(*form, ops);
	}

	U32 Asm::emitPatchable(Mn mn, const Operand& op0, const Operand& op1) {
		emit(mn, op0, op1);
		const Operand& last = op1.kind == OperandKind::None ? op0 : op1;
		B32 ripDisp = last.kind == OperandKind::Mem && last.mem.rip;
		assert((last.kind == OperandKind::Rel || ripDisp) && !last.symbol &&
					 "no patchable field ends the instr");
		return here() - 4;
	}

	void Asm::encode(const Form& form, const Operand* const ops[4]) {
		const Operand& opcodeReg = *ops[form.en.opcodeReg];
		const Operand& reg = *ops[form.en.reg];
		const Operand& rm = *ops[form.en.rm];
		U32 regField = form.digit | reg.reg; // one of them is 0
		U32 immBytes = 0;
		if(form.en.imm < 3)
			immBytes = detail::immSize(form.specs[form.en.imm]);
		U32 rex = (regField >> 3) << 2 | rmRex(rm) | opcodeReg.reg >> 3;
		if(needsRex8(*ops[0]) || needsRex8(*ops[1]))
			rex |= 0x40;
		opcode(form.opcode, rex, opcodeReg.reg & 7);
		if(rm.kind != OperandKind::None)
			modrm(regField, rm, immBytes);
		if(immBytes)
			immediate(*ops[form.en.imm], immBytes);
	}

	// spl, bpl, sil and dil need a rex, else they mean ah, ch, dh and bh
	B32 Asm::needsRex8(const Operand& o) {
		return o.kind == OperandKind::Gp && o.width == 1 && o.reg >= RSP && o.reg <= RDI;
	}

	U32 Asm::rmRex(const Operand& rm) {
		if(rm.kind != OperandKind::Mem)
			return rm.reg >> 3;
		return rm.mem.base >> 3 | (rm.mem.index >> 3) << 1;
	}

	// prefix -> rex -> opcode bytes, see x86_forms.inc
	void Asm::opcode(U64 bytes, U32 rex, U32 lowReg) {
		U32 shift = 0;
		while(bytes >> shift > 0xff)
			shift += 8;
		U8 top = (U8)(bytes >> shift);
		if(shift && (top == 0x66 || top == 0xf2 || top == 0xf3)) {
			b(top);
			shift -= 8;
			top = (U8)(bytes >> shift);
		}
		if(shift && (top & 0xf0) == 0x40) {
			rex |= top;
			shift -= 8;
		}
		if(rex)
			b((U8)(0x40 | rex));
		for(; shift; shift -= 8)
			b((U8)(bytes >> shift));
		b((U8)(bytes + lowReg));
	}

	void Asm::modrm(U32 regField, const Operand& rm, U32 immBytes) {
		if(rm.kind != OperandKind::Mem)
			return b((U8)(0xc0 | ((regField & 7) << 3) | (rm.reg & 7)));
		if(!rm.mem.rip)
			return modrmMem(regField, rm.mem);
		b((U8)(0x05 | ((regField & 7) << 3)));
		assert((rm.symbol || !immBytes) && "a patched rip disp must end the instr");
		if(rm.symbol) // the disp counts from the end of the instr
			relocs.push_back({here(), *rm.symbol, RelocKind::Pc32, -4 - (I64)immBytes});
		d32(0);
	}

	void Asm::modrmMem(U32 reg, const Mem& mem) {
		U32 mod = 2;
		if(mem.disp == 0 && (mem.base & 7) != 5)
			mod = 0;
		else if(mem.disp == (I32)(I8)mem.disp)
			mod = 1;
		B32 sib = mem.index != RSP || (mem.base & 7) == 4;
		b((U8)((mod << 6) | ((reg & 7) << 3) | (sib ? 4 : (mem.base & 7))));
		if(sib)
			b((U8)(((mem.scaleLog2 & 3) << 6) | ((mem.index & 7) << 3) | (mem.base & 7)));
		if(mod == 1)
			b((U8)mem.disp);
		else if(mod == 2)
			d32((U32)mem.disp);
	}

	void Asm::immediate(const Operand& o, U32 bytes) {
		U32 at = here();
		code.resize(at + bytes);
		le::wr(&code[at], (U64)o.value, bytes); // a rel32 starts as 0
		if(o.symbol)
			relocs.push_back({at, *o.symbol, RelocKind::Plt32, -4});
	}

	void Asm::patchRel32(U32 dispAt, U32 target) {
		U32 rel = (U32)((I32)target - (I32)(dispAt + 4));
		le::patch32(code, dispAt, rel);
	}
} // namespace rat::x86
