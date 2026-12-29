## Backends

A backend translates the [graph](IR.md) of a function to machine code. The scheduler assigns the nodes to blocks, and the lowering translates them to [machine IR](#machine-ir), which can use any number of virtual registers. The register allocator maps these to physical registers and stack slots, and the encoder emits the bytes. Of these steps, only the lowering and the encoder depend on the target. Currently, [x86-64](#x86-64) is the only target.

### Schedule

The [scheduler](../src/backend/codegen/schedule.h) uses the [global code motion](https://dl.acm.org/doi/10.1145/207110.207154) algorithm by Cliff Click. A [pure](IR.md#edges) node can be placed in any block between its inputs and its users. The scheduler selects the block in the fewest loops and, if there are several, the one closest to the users. For example:

```c
void scale(int* p, int n, int a, int b) {
  for(int i = 0; i < n; ++i)
    if(p[i]) p[i] = a * b;
}
```

At `-O1`, `a * b` is computed only once, at the start of the function. Without the loop, it would be computed in the arm of the `if`.

Stores and calls have side effects and stay in the block of their control input. A load can be moved up from this block to leave a loop, but not above its [memory](IR.md#memory) input. It is never moved down, because a store may have changed the memory by then. Volatile loads are not moved.

Loads and integer divisions can trap, so they are only moved above a branch if the move is known to be safe. Divisions are safe if the divisor is a constant other than 0 or -1. Loads are only safe if they read from the start of a global that the module defines, such as `A[0]` but not `A[1]`. An unsafe division is also never moved up out of a block that contains a call, because the call may be a check that exits if the divisor is 0.

`f32` and `f64` constants and addresses of globals are only moved out of the innermost loop. They are cheap to recompute, and moving them further would occupy a register for a longer time.

### Machine IR

Machine IR represents a function as blocks of target instructions. The following function uses `y` after a call:

```c
long g(long);
long h(long x, long y) { return g(x) + y; }
```

At `-O1`, `h` is lowered to the following instructions, where `v1` to `v4` are virtual registers and the physical registers are given by the calling convention:

```text
copy            v1, rdi               ; x
copy            v2, rsi               ; y
copy            rdi, v1               ; the argument of g
call            rdi, g, #68719476736  ; alignment and size of the stack arguments
copy            v3, rax               ; the result of g
copy            v4, v3                ; because add writes over its first operand
add             v4, v2
copy            rax, v4               ; the result of h
ret             rax
```

Each line is a [`MachineInstr`](../src/backend/codegen/machine_function.h), whose meaning is only known to the target. The register allocator mainly considers which registers an instruction reads (`uses`), writes (`defs`) and overwrites as a side effect (`clobbers`). The call to `g` clobbers all caller-saved registers.

### Register allocation

The [register allocator](../src/backend/codegen/reg_alloc.h) assigns a physical register or a stack slot to each virtual register. This is `h` after register allocation and [`x86-peephole`](PASSES.md#machine-passes), which deletes copies from a register to itself:

```text
copy            rbx, rsi              ; y has to survive the call
call            rdi, g, #68719476736  ; x is still in rdi
add             rax, rbx              ; the result of g is still in rax
ret             rax
```

Two virtual registers of the same class can be merged into a *bundle* if one is copied to the other and their live ranges do not overlap. The bundle is assigned a single register or stack slot, and the copies inside it are deleted, such as the copy from `v3` to `v4`. A [`phi`](IR.md#branches) is lowered to copies at the end of each block that jumps to its `region`. Copies in deeper loops are merged first, because each merge extends a live range and can prevent a later merge.

Short bundles in deep loops are assigned first, because they are easy to fit and expensive to spill. The allocator prefers a physical register that the bundle is copied to or from, such as `rdi` for `x`. If this is not possible, the bundle is assigned the first register that is free for its whole live range, or a stack slot if there is none. On x86-64, the callee-saved registers `rbx` and `r12` to `r15` are tried last.

Bundles are not evicted, and live ranges are not split. In [measurements](https://hexrat.cc/pages/blog/2026_10_07), the cost of this was small.

Most machine instructions in rat only operate on registers. Each register class (general purpose and SSE) has a few scratch registers, which hold spilled operands and results and are never assigned to a bundle.

Spilled values can share a stack slot if they are not needed at the same time. In a function that calls `setjmp`, slots are not shared and copies are not merged, because a value may be needed again after a `longjmp`. `sroa` also skips such a function, because a load after a `longjmp` must read the last stored value. The frontend must set `callsSetjmp` and `noInline` in the `getAttrs()` of such a function. Without `noInline`, it could be inlined into a function without `callsSetjmp`.

#### Local mode

In local mode, the register allocator processes one block at a time, and a value that is needed in more than one block always stays in its own stack slot. This is less work but produces slower code. `ratcc` (`bin/cc`) uses local mode at `-O0`, unless `-fmachine-passes` is given.

### Adding a target

A target is described by a `TargetInfo` from [`target/target.h`](../src/backend/target/target.h), which provides the registers and four hooks that the register allocator calls for copies, stack slots, spills and reloads. These hooks are null by default, and all four must be set.

Pointers are always 64 bits wide, so 32-bit targets are not supported. A target can have at most 63 registers, because register sets are 64-bit masks and 0 means no register. It can have at most four register classes. This limit is not checked, and `regalloc` writes past the end of an array if it is exceeded.

Except for calls and copies, an instruction needs a scratch register for each spilled register that it reads, unless a normal register is free. For example, an integer store to `[base + index*8]` would need up to three, but x86-64 only has two, `r10` and `r11`. `x86-lower` therefore computes the address with a `lea` first. Other targets with such an instruction must do the same or provide a third scratch register.

A target also needs its own versions of [`x86-lower`](../src/backend/pass/emit/x86/x86_lower.cpp) and [`x86-encode`](../src/backend/pass/emit/x86/x86_encode.cpp), which must be added to [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp). The ELF writer only supports x86-64 and cannot be reused.

With the [C++ API](API.md), the caller selects the target, while `ratcc` always uses `X86Target`. Changing this in [`src/compiler/main.cpp`](../src/compiler/main.cpp) is not sufficient, because struct passing, type sizes, predefined macros and linking also assume x86-64.

### x86-64

The x86-64 backend emits ELF object files for Linux and follows the System V ABI. These files can be linked with any system linker or with `bin/link`. If the code takes the address of a function in a shared library, as in `f = puts;`, `gcc` and `clang` report a relocation error unless `-no-pie` is used.

#### Values and registers

The upper half of a register that holds an `int` is undefined. The value must be extended before all 64 bits are used, for example for an array index. This also applies to other narrow integers except `i1`, for which the whole register is 0 or 1.

Keeping every `int` sign-extended would require a `movsxd` for almost every load. Zen 3 [cannot predict store forwarding](https://hexrat.cc/pages/blog/2026_12_23) for such a load, and a small benchmark took 20 seconds instead of 6.

Most arithmetic and logic uses 64-bit instructions even for an `int`, because the low 32 bits of the result are the same. On Zen 3, a 32-bit `add` was 12% slower than a 64-bit one when its result was sign-extended for an array index. Right shifts and divisions of integers of 32 bits or less use the 32-bit form, which does not read the undefined upper half.

Floats and vectors are held in SSE registers. On Linux, a call can overwrite all of them, so a float that is needed after a call is spilled. A `long double` (`f128` in the IR) is an 80-bit x87 value and is always held in a 16-byte stack slot.

Vector code from [`slp`](PASSES.md#ir-passes) requires SSE4.1, and there is no flag to disable this. For older CPUs, compile without `slp`, for example at `-O0`. Scalar code only requires baseline x86-64.

#### Calling convention

The IR has no struct types, so the frontend must split a small struct argument into its 8-byte parts. A struct that is passed on the stack must be `byval` in the [`CallAbi`](../src/backend/ir/node.h) of both the call and the called function. The C frontend implements this in [`emit/emit_abi.cpp`](../src/compiler/emit/emit_abi.cpp).

`char` and `short` arguments are extended to 32 bits before the call, as code from clang expects. The IR [does not specify whether an integer is signed](IR.md#types), so these arguments are sign-extended by default. The C frontend sets `zeroExt` in the `CallAbi` for `unsigned char` and `unsigned short`.

Before a variadic call, `al` is set to the number of SSE registers that hold arguments. If it is 0, the callee does not save them.

#### Encoding

Functions without calls often have no stack frame, which saves the push and pop of `rbp`. A frame is needed for data on the stack (for example a spilled value or a saved `rbx`) and for x87 code and `setjmp`.

Jumps are always encoded with a 32-bit offset, which the encoder can fill in later without moving code. A jump to a nearby target therefore takes 5 or 6 bytes instead of 2.

The encodings are listed in [`x86_forms.inc`](../src/asm/x86/x86_forms.inc) in the notation of the Intel manual. After a change, run `make` and then `bin/asm-test` in the repository root, which checks the bytes against a golden file.

#### Object files

A global is only placed in `.rodata` if it is `const` in the [IR](IR.md#globals), such as a string literal. C variables are never `const` in the IR, so `const int limit = 8;` is placed in `.data`.

An `.eh_frame` section is emitted even without `-g`, because `backtrace()` needs it. With `-g`, [DWARF 5](../src/backend/target/dwarf.h) debug info is also emitted.

#### Looking at the machine code

[`x86-cfg-emitter`](PASSES.md#tool-passes) prints the machine IR as a graph. It shows virtual registers before `regalloc` and physical registers after it:

```bash
bin/cc -c -O1 -fmachine-passes=x86-lower,x86-cfg-emitter file.c -o before.dot
bin/cc -c -O1 -fmachine-passes=x86-lower,regalloc,x86-cfg-emitter file.c -o after.dot
dot -Tsvg after.dot -o after.svg
```

At `-O1`, `x86-peephole` and `x86-layout` run after `regalloc`, so `after.dot` is not the final code. To see the final code, disassemble the object file:

```bash
bin/cc -c -O1 file.c -o file.o && objdump -d -M intel file.o
```
