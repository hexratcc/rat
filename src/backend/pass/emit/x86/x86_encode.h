#ifndef RAT_PASS_EMIT_X86ENCODE_H
#define RAT_PASS_EMIT_X86ENCODE_H

#include "core.h"

#include "pass/emit/x86/x86_op.h"
#include "pass/pass.h"
#include "target/dwarf.h"
#include "target/x86/x86_abi.h"

#include <iosfwd>

namespace rat {
	struct Global;
	struct ObjectFile;

	struct X86EncodePass : MachinePass {
		explicit X86EncodePass(std::ostream& os)
		: os(&os) {}

		B32 run(Module& module, const Function& fn, MachineFunc& mf, const TargetInfo& target) override;
		void finish(Module& module, const TargetInfo& target) override;
	private:
		struct JumpFix {
			U32 dispAt;			 // offset of the rel32 displacement in code
			I32 targetBlock; // block the jump targets
		};

		struct PendingTable {
			U32 leaDispAt;		 // rip-relative disp of the lea that loads the table base
			List<I32> targets; // slot target blocks
		};

		struct PlacedFunc {
			const Function* fn;
			U32 offset;		// in text
			U32 relocEnd; // one past its last reloc
		};

		// a debug var location not yet closed into a VarRange, lists of them are sorted by inst
		struct OpenVarRange {
			U32 inst;
			VarLoc loc; // reg is a PhysReg
			U32 start;

			B32 operator<(U32 other) const { return inst < other; }
		};
		// the open ranges at one point, and the slots a dropped dead store left stale
		struct VarState {
			List<OpenVarRange> live;
			List<VarLoc> stale;
			U64 liveRegs = 0; // superset of the regs live holds
		};
		static constexpr U32 kNoPc = ~0u;									// solving, no ranges
		static constexpr U64 kMaxVarTrackCost = 20000000; // instrs times tracked vars
		static constexpr U32 kByvalInlineBytes = 64; // by-value args up to this copy through an xmm

		static void emitGlobal(ObjectFile& obj, const Global* g, U32 ptrBytes);
		void defineFunctions();

		static B32 touchesFrame(const MachineOperand& o);
		static B32 needsFrame(const MachineInstr& in);
		U32 planFrame();
		void patchJumps();
		void encodeFunction(const MachineFunc& f, x86::Asm& asm_);

		static x86::Reg toGp(PhysReg p) { return (x86::Reg)(p - X86Target::kGpBase); }
		static x86::Reg gpOf(const MachineOperand& o) { return toGp(o.phys); }
		static U32 xmmOf(const MachineOperand& o) { return o.phys - X86Target::kXmmBase; }
		static x86::Operand regOperand(const MachineOperand& o, U32 gpWidth);
		// [rbp + slot] for a frame slot use0, else see X86LowerPass::sibBits
		static x86::Mem memOf(const MachineInstr& in, U32 indexUse);
		void load(x86::Reg dst, const x86::Mem& mem, U32 width, B32 sign);
		void store(const x86::Mem& mem, x86::Reg src, U32 width);
		void loadXmm(U32 x, const x86::Mem& mem, U32 width);
		void storeXmm(U32 x, const x86::Mem& mem, U32 width);
		static U8 laneSel(U32 lane, U32 esz);
		void readGp(const MachineOperand& o, x86::Reg r);
		void copyXmm(U32 d, U32 s);
		void emitCopy(const MachineInstr& in);
		void emitLoadImm(const MachineInstr& in);
		void emitStackAlloc(const MachineInstr& in);
		void emitSetJmp(const MachineInstr& in);
		void emitLongJmp(const MachineInstr& in);
		void emitStore(const MachineInstr& in);
		void emitFLoad(const MachineInstr& in);
		void emitAlu(const MachineInstr& in, x86::Mn mn, U32 width);
		void emitDiv(x86::Mn divide, U32 width);
		void emitExtBits(const MachineInstr& in, B32 sign);
		void testReg(const MachineOperand& o);
		void setccExt(U8 cc, x86::Reg d);
		void emitFSign(const MachineInstr& in, B32 abs);
		void emitFCmpFlags(const MachineInstr& in);
		void emitVSplat(const MachineInstr& in);
		void emitVExtract(const MachineInstr& in);
		void pshufd(U32 d, U32 s, U8 sel);
		void fldSlot(const MachineOperand& o);
		void fstpSlot(const MachineOperand& o);
		void emitX87StoreMem(const MachineInstr& in);
		void emitX87ToInt(const MachineInstr& in);
		void emitX87FromSse(const MachineInstr& in);
		void emitX87Arith(const MachineInstr& in);
		void emitX87Cmp(const MachineInstr& in);
		void emitVaStart(const MachineInstr& in);
		void copyByval(const MachineOperand& src, U32 bytes, I32 off);
		static U32 callTargetUse(const MachineInstr& in);
		void storeStackArgs(const MachineInstr& in, U32 targetUse);
		void mirrorSseArgs(const MachineInstr& in, U32 targetUse);
		void emitCall(const MachineInstr& in);
		void realignArgs(U32 total, U32 align);
		void emitRet();
		void emitSwitchJump(const MachineInstr& in);
		void emitBr(const MachineInstr& in, I32 fallthrough);
		void emitInst(const MachineInstr& in, I32 fallthrough);
		void emitSse(const MachineInstr& in);
		void emitMnInstr(const MachineInstr& in);
		void emitX87(const MachineInstr& in);
		void prologue();
		void markCfi(CfiOp::Kind kind, PhysReg reg, I32 value);
		void markLine(U32 loc);
		void markScope(U32 loc, U32 start, U32 end);
		void recordVars(const Function& f);
		static VarLoc toVarLoc(const MachineOperand& o);
		static B32 writesSlot(const MachineInstr& in, I64 cfaOff);
		static B32 writesAnySlot(const MachineInstr& in);
		void closeRange(const OpenVarRange& open, U32 end);
		void setLoc(List<OpenVarRange>& live, U32 inst, VarLoc loc, U32 pc);
		void applyRecords(VarState& vars, U32 chain, U32 pc);
		static void freshen(List<VarLoc>& stale, const MachineInstr& in);
		void clobber(VarState& vars, const MachineInstr& in, U32 pc);
		static B32 meet(VarState& into, const VarState& from);
		void walkBlock(U32 bi, VarState& vars, B32 emit);
		void trackVars(U32 instCount);
		void solveVars();
	private:
		std::ostream* os;
		UniquePtr<ObjectFile> obj;
		List<U8> code;
		List<AsmReloc> relocs; // text, every function so far
		List<PlacedFunc> placed;
		List<EncodedFunc> encoded;					// elf only, one per placed function
		EncodedFunc* encodedFunc = nullptr; // the function being encoded, null on coff
		U32 scope = 0;											// of the last located instr
		List<VarState> varsIn;							// block index -> var state at its start, empty untracked
		const X86CallConv* conv = &abi::kSysV;
		const MachineFunc* fn = nullptr;
		const X86FrameLayout* fl = nullptr;
		x86::Asm* a = nullptr;
		List<U32> blockOffset; // block id -> byte offset in code
		List<JumpFix> fixes;
		List<PendingTable> tables;
		U32 frameSize = 0;
		B32 omitFrame = false;
		B32 hasDynAlloca = false;
	};
} // namespace rat

#endif
