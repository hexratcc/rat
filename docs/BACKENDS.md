## Backends

A backend turns the [graph](IR.md) into machine code in three steps:

1. **Schedule.** Put every node into a block, in an order.
2. **Lower.** Select machine instructions over virtual registers.
3. **Allocate registers.** Give each virtual register a physical register or a stack slot.

Steps 1 and 3 are target-independent. The first sections cover them and the [machine IR](#machine-ir) between them. Step 2 and the final encoding are target-specific. x86-64 is the only backend. The last section, [x86-64](#x86-64), covers it.

### Schedule

[`codegen/schedule.h`](../src/backend/codegen/schedule.h). The graph has no blocks, so the scheduler builds them from the control nodes. This is global code motion (Click, 1995).

**Blocks.** A block starts at a `region`, at a [projection](IR.md#tuples-and-projections) of an `if` or `switch`, or at the entry. It ends at an `if`, a `switch`, a `return` or a jump into a `region`. A `call` does not end a block. Stores, calls and other nodes with side effects stay in the block of their control input.

**Dominators and loops.** The scheduler builds the dominator tree with the iterative algorithm of Cooper, Harvey and Kennedy. An edge to a block that dominates its source is a back edge. The loop depth of a block is the number of loops that contain it.

**Placement.** Each [pure](IR.md#edges) node gets two limits:

- *early*: the block of its inputs that is deepest in the dominator tree,
- *late*: the nearest common dominator of its uses.

The scheduler walks up the dominator tree from late to early. It picks the block on this path with the smallest loop depth, and on a tie the one nearest to late. So a node moves out of a loop when its inputs allow it. A global address or an `f32` or `f64` constant stops at the first block on this path with a smaller loop depth than late.

The late block of a load is the block of its control input. So a load can move up but never down. A volatile load stays in its control block.

Special cases:

- A division that can trap, a load that can fault, and any node that uses their results do not move above a branch. A load whose pointer is a non-alias global that this module defines, and that is no wider than the global, cannot fault, so it can move.
- Integer constants get no block. The lowering makes them again at each use.
- A pure node with no used result gets no block and no code. A load always keeps its block.

**Order in a block.** Nodes keep their creation order when legal. A store comes after the loads that it can overwrite. For the other order rules, see [`codegen/schedule.cpp`](../src/backend/codegen/schedule.cpp).

[memoryopt](PASSES.md#ir-passes) uses the dominator tree of the scheduler.

### Machine IR

[`codegen/machine_function.h`](../src/backend/codegen/machine_function.h). A small target-independent form:

- `MachineFunc` has a list of `MachineBlock`s, a register class per virtual register and the frame size.
- `MachineInstr` has a backend opcode, defs, uses, a clobber mask of physical registers and two backend-defined immediates.
- `MachineOperand` is a virtual register, a physical register, an immediate, a stack slot (`FrameSlot`), a symbol or a block.

### Register allocation

[`codegen/reg_alloc.h`](../src/backend/codegen/reg_alloc.h). The allocator uses priority-based bin packing and does not know the target. Register classes come from the target's `RegisterInfo`, and spill and reload code comes from `RegAllocHooks`.

A *bundle* is a group of virtual registers that get the same register or stack slot.

1. **Positions.** Instruction `i` reads at position `2i` and writes at position `2i + 1`. In a copy the source range ends at the read, so the result can take the source register. Other instructions keep their inputs live until the write.
2. **Live ranges.** Exact liveness gives each virtual register a list of segments, with holes between them. Physical registers used by calls and fixed operands are marked busy. A value that lives across a call can only get a callee-saved register.
3. **Coalescing.** Two virtual registers joined by a copy go into one bundle when their ranges do not overlap. Copies in deeper loops go first. Then the copy is deleted.
4. **Assignment.** Each use and def adds `3^loopDepth` (at most `3^11`) to the weight of its bundle. The sum is divided by the square root of the live range length. Heavier bundles go first. A bundle takes its *hint*, the physical register at the other end of a copy, if it is free. Else it takes the first free register. If no register is free, the whole bundle goes to a stack slot. A spilled bundle reuses a stack slot of its register class when the last bundle in that slot ends before it starts.
5. **Rewrite.** A spilled value is loaded into a temporary register before each use and stored after each def. The scratch registers of a class are never allocated, so they are usually free for this. For the exceptions, see [`codegen/reg_alloc.cpp`](../src/backend/codegen/reg_alloc.cpp).

#### Local mode

In local mode, a value live in more than one block always stays in its own stack slot. Bundles go in virtual register order, not by weight. The default `ratcc -O0` pipeline runs `regalloc` in local mode. With `-fmachine-passes`, `regalloc` never runs in local mode.

### Adding a target

A target gives:

- a `TargetInfo` with its `RegisterInfo` (register classes, callee-saved and scratch registers) and `RegAllocHooks`. There can be at most 4 register classes. Physical register numbers go from 1 to 63, because 0 means no register.
- a lowering machine pass that makes `MachineInstr`s from the schedule,
- an encoding machine pass that writes the object file. The object writer only writes ELF.

Register the new passes in [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp). `ratcc` always uses `X86Target` and the x86 pass list, so add the target and its pipeline to [`src/compiler/main.cpp`](../src/compiler/main.cpp). Use the x86 files, described in [x86-64](#x86-64), as the model.

### x86-64

The x86-64 backend writes ELF relocatable objects for Linux and the System V ABI. Link them with any system linker or with `bin/link`. For the x86 passes and the pipeline at each `-O` level, see [passes](PASSES.md#pipeline).

#### Values and registers

- Integers and `ptr` live in general purpose registers.
- `f32`, `f64` and vectors live in SSE registers.
- `f128` (C `long double`) lives in a 16-byte stack slot. Each operation loads it onto the x87 stack and stores the result back.
- The bits of an integer register above the width of the type are undefined. An `i1` is always 0 or 1.
- Integers of 32 bits or less use 32-bit shifts, rotates, negates, divides, bit scans, byte swaps and compares. An 8, 16 or 32-bit compare uses one 64-bit compare instead when both sides are already sign-extended, or both are zero-extended and the compare is unsigned or an equality. All other arithmetic and logic instructions use the 64-bit form.
- Scalar code uses only baseline x86-64. Vector code from [slp](PASSES.md#ir-passes) uses SSE4.1. No flag turns off SSE4.1.

The [register allocator](#register-allocation) uses these registers:

- **General purpose**: allocation order `rax rcx rdx rsi rdi r8 r9`, then callee-saved `rbx r12 r13 r14 r15`. Scratch: `r10 r11`.
- **SSE**: allocation order `xmm0` to `xmm13`, all caller-saved. Scratch: `xmm14 xmm15`.

It never allocates `rsp`, `rbp` (the frame pointer) or the scratch registers.

#### Calling convention

[`target/x86/x86_abi.h`](../src/backend/target/x86/x86_abi.h). One constant table, `abi::kSysV`, holds the System V rules: the argument registers, the first stack argument offset, the size of the register save area for variadic functions and the callee-saved registers.

`X86ArgAssigner` gives each argument, in order, a register or a stack slot. An integer takes the next of `rdi rsi rdx rcx r8 r9`, a float the next of `xmm0` to `xmm7`. When those registers run out, the argument goes on the stack. A `long double` and a `byval` argument (see the call's [`CallAbi`](../src/backend/ir/node.h)) always go on the stack. The C front end marks a struct `byval` when System V puts it in memory (larger than 16 bytes, or it holds a `long double`), or when its 8-byte parts do not fit in the free argument registers. Else it passes the 8-byte parts in registers. Call lowering, the prologue and the variadic frame layout all use `X86ArgAssigner`, so they always agree.

- Integers return in `rax`, floats and vectors in `xmm0`, `long double` in `st(0)`. A small struct returns in up to two of `rax`, `rdx`, `xmm0` and `xmm1`.
- Integer arguments narrower than 32 bits are widened to 32 bits.
- A variadic call sets `al` to the number of SSE registers used.

#### Frame

The [x86-encode](PASSES.md#machine-passes) pass makes a standard frame: `push rbp`, `mov rbp, rsp`, `sub rsp, size`, then pushes the callee-saved registers that the function uses. A function gets no frame when it is not variadic and has none of these: stack slots, callee-saved registers, calls, x87 code, dynamic stack allocation, `setjmp` or `longjmp`.

Jumps always use a 32-bit offset (`rel32`). A `switch` uses a jump table after the function code. Its entries are offsets from the table, so it needs no relocations.

#### Object files

[`target/object_file.h`](../src/backend/target/object_file.h) is a small object model. [`target/x86/x86_elf.cpp`](../src/backend/target/x86/x86_elf.cpp) writes it as ELF.

- **Sections.** `.text`, `.rodata`, `.data`, `.bss`, `.eh_frame` and the DWARF sections. A global with only zero bytes goes to `.bss`, a `const` global to `.rodata` and the others to `.data`.
- **Symbols.** Internal functions and globals are local symbols, the others are global.

Each relocation kind below gives its value in parentheses, then its use. S is the symbol address, A the addend, P the address of the patched bytes and L the address of the symbol's PLT entry.

- `Abs64` (`S + A`): pointers in global data, addresses in debug sections.
- `Pc32` (`S + A - P`): `rip`-relative addresses, `.eh_frame`.
- `Plt32` (`L + A - P`): direct calls.
- `Abs32` (`S + A`): offsets into another debug section.

#### Debug info

`x86-encode` always writes `.eh_frame`, so debuggers and unwinders can walk the stack. If the module has debug info (`ratcc -g`), it adds DWARF 5: line tables, functions, inlined functions, scopes, types and variable locations. See [`target/dwarf.h`](../src/backend/target/dwarf.h).

#### Assembler

[`src/asm/x86`](../src/asm/x86/) encodes instructions from the table of instruction forms in [`x86_forms.inc`](../src/asm/x86/x86_forms.inc). The table uses the notation of the Intel manual. `bin/asm-test` checks the encodings against a golden file.

#### Looking at the machine code

Run [x86-cfg-emitter](PASSES.md#tool-passes) before `regalloc` to see virtual registers, or after it to see physical registers.

```bash
bin/cc -c -O1 -fmachine-passes=x86-lower,x86-cfg-emitter file.c -o before.dot
bin/cc -c -O1 -fmachine-passes=x86-lower,regalloc,x86-cfg-emitter file.c -o after.dot
dot -Tsvg after.dot -o after.svg
```

To see the final code, compile to an object and disassemble it:

```bash
bin/cc -c -O1 file.c -o file.o && objdump -d -M intel file.o
```
