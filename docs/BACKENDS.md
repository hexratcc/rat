## Backends

An `add` in the [graph](IR.md) of a function doesn't belong to a block, so the scheduler has to pick one first. The lowering then turns the nodes into [machine IR](#machine-ir) as if there were unlimited registers. The register allocator replaces them with real ones, like `rax`, and moves the values that don't fit to the stack. At the end the encoder writes the bytes. Of these, only the lowering and the encoder depend on the target, and so far [x86-64](#x86-64) is the only one.

### Schedule

The graph doesn't say where the multiplication in this loop has to run:

```c
void scale(int* p, int n, int a, int b) {
  for(int i = 0; i < n; ++i)
    if(p[i]) p[i] = a * b;
}
```

`a` and `b` are ready at the start of the function, and the product is only used in the arm of the `if`. The [scheduler](../src/backend/codegen/schedule.h) can put a [pure](IR.md#edges) node like this into either block or any block in between, and it takes the one in the fewest loops. At `-O1` that's the start of the function, and `a * b` only runs once. When there's a tie, it takes the block closest to the use. Without the loop that's the arm, and the multiplication only runs when it's needed. This is Cliff Click's [global code motion](https://dl.acm.org/doi/10.1145/207110.207154).

A store or a call has a side effect, so it can't move like that. It stays in the block of its control input. A load starts out there too, but it can move up to get out of a loop, as far as its [memory](IR.md#memory) input. It never moves down, because a store may have changed the bytes by then. A volatile load doesn't move at all.

If the load in `if(p) x = *p;` moved above the branch, the program would crash when `p` is null. So the scheduler doesn't move a load or an integer division above a branch unless that's known to be safe. A division is safe if the divisor is a constant other than 0 or -1. A load is only safe if it reads from the start of a global that the module defines, like `A[0]` but not `A[1]`.

A call can protect a division too, like a `check(d)` that exits when `d` is 0. The scheduler doesn't know which calls return. That's why an unsafe division never moves up out of a block with a call in it.

The address of a global could move out of every loop, but then it would keep a register busy the whole time, and it's cheap to compute again. So it only leaves the innermost loop, and so do `f32` and `f64` constants.

### Machine IR

This function still needs `y` after the call:

```c
long g(long);
long h(long x, long y) { return g(x) + y; }
```

After the lowering at `-O1` it looks like this. `v1` to `v4` are virtual registers, and the physical ones come from the calling convention:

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

Each line is a [`MachineInstr`](../src/backend/codegen/machine_function.h). Only the target knows what it does. The register allocator mostly looks at which registers the instruction reads (`uses`), writes (`defs`) and destroys along the way (`clobbers`). The call to `g` destroys all the caller-saved ones.

### Register allocation

Here's `h` after the [register allocator](../src/backend/codegen/reg_alloc.h) and [`x86-peephole`](PASSES.md#machine-passes), which deletes copies from a register to itself:

```text
copy            rbx, rsi              ; y has to survive the call
call            rdi, g, #68719476736  ; x is still in rdi
add             rax, rbx              ; the result of g is still in rax
ret             rax
```

The only copy that's left moves `y` to `rbx`, because `g` can overwrite `rsi`.

`v3` isn't needed after it's copied to `v4`. Its live range ends there, so the two go into one *bundle* with a single register or stack slot, and the copy is deleted. That works for any copy between two virtual registers of the same kind, as long as their live ranges don't overlap. A [`phi`](IR.md#branches) becomes copies too, at the end of each block that jumps to its `region`. Copies in deeper loops are merged first, because every merge makes a live range longer and can block a later one.

A bundle that's copied to or from a physical register takes that one if it's free, which is how `x` stays in `rdi`. Otherwise it gets the first register that's free for its whole live range, or a stack slot if there's none. On x86-64 the search starts with the caller-saved ones, because a function has to save `rbx` and `r12` to `r15` before it uses them. Short bundles in deep loops get their register first. They're easy to fit in, and in a stack slot they would slow down every iteration.

Bigger allocators can also take a register back from a bundle, or split its live range. I left that out. In [my measurements](https://hexrat.cc/pages/blog/2026_10_07) it didn't cost much.

Most machine instructions in rat only work on registers. A value that was spilled to the stack has to be loaded before the instruction, and a spilled result is stored after it. That takes a register too, so each register class (general purpose and SSE) has a few scratch registers that no bundle ever gets.

Two spilled values can share a stack slot if they aren't needed at the same time. That goes wrong with `setjmp`, because after a `longjmp` the code may need the first value again, and by then the second one has overwritten it. So in a function that calls `setjmp`, every spilled value gets its own slot and no copies are merged. If you build the IR yourself, set `callsSetjmp` in `getAttrs()` so that the allocator knows about it, and `noInline` so that the function isn't copied into one without the flag.

#### Local mode

At `-O0`, `ratcc` (`bin/cc`) uses local mode, where the allocator only looks at one block at a time. That's less work, but the code gets slower, because a value that's needed in more than one block always stays in its own stack slot. With `-fmachine-passes`, `regalloc` runs in full, even at `-O0`.

### Adding a target

A new target starts with a `TargetInfo` from [`target/target.h`](../src/backend/target/target.h). It describes the registers and has four hooks that the register allocator calls for copies, stack slots, spills and reloads. Set all four, because they're null by default. If only the one for spills is missing, everything works until the first value gets spilled, and then `regalloc` crashes.

A 32-bit target won't work, because pointers are always 64 bits wide. You also can't have more than 63 registers, because a set of them is a 64-bit mask and 0 means no register. There's only room for four register classes, and with a fifth one `regalloc` writes past the end of an array.

An integer store to `[base + index*8]` would read three registers. If all three were spilled, it would need three scratch registers to load them again, but x86-64 only has two, `r10` and `r11`. The allocator can take a normal register if one is free, but you can't count on that. So `x86-lower` first puts the address into a single register with a `lea`. If your target has an instruction like that, it needs a third scratch register or the same trick.

Then you write your own versions of [`x86-lower`](../src/backend/pass/emit/x86/x86_lower.cpp) and [`x86-encode`](../src/backend/pass/emit/x86/x86_encode.cpp), and add them to [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp). You can't reuse the code that writes the ELF file either, because it only knows x86-64.

With the [C++ API](API.md) you pick the target yourself. `ratcc` always uses `X86Target`, and changing that in [`src/compiler/main.cpp`](../src/compiler/main.cpp) isn't enough. It also assumes x86-64 when it passes structs, picks type sizes, predefines macros and links.

### x86-64

The x86-64 backend writes ELF object files for Linux and follows the System V ABI. You can link them with any system linker or with `bin/link`. If your code takes the address of a function in a shared library, as in `f = puts;`, `gcc` and `clang` stop with a relocation error unless you pass `-no-pie`.

#### Values and registers

An `int` only fills half of its register, and the other half can be anything. Code that needs all 64 bits, like an array index, has to extend it first. Other narrow integers work the same way, except for an `i1`, where the whole register is 0 or 1.

I used to keep every `int` sign-extended instead, and loaded almost every one with a `movsxd`. But Zen 3 [can't predict store forwarding](https://hexrat.cc/pages/blog/2026_12_23) for a load like that, and a small benchmark took 20 seconds instead of 6.

Most arithmetic and logic uses 64-bit instructions, even for an `int`. The low 32 bits are the same either way, and on my Zen 3 a 32-bit `add` was 12% slower than the 64-bit one when its result was sign-extended for an array index. A 64-bit right shift or division would read the undefined upper half, so these use the 32-bit form for integers of 32 bits or less.

Floats and vectors live in SSE registers. On Linux a call can overwrite all of them, so a float that's still needed after one goes to the stack. A `long double` (`f128` in the IR) is always there. It's an 80-bit x87 number in a 16-byte slot and never gets a register.

Vector code from [`slp`](PASSES.md#ir-passes) uses SSE4.1, and no flag turns that off. If it crashes with an illegal instruction on an old CPU, compile without `slp`, for example at `-O0`. Scalar code only uses baseline x86-64.

#### Calling convention

The backend can't see that two integers were one struct in C. If you build the IR yourself, you have to split a small struct into its 8-byte parts. A struct that goes on the stack has to be `byval` in the [`CallAbi`](../src/backend/ir/node.h) of both the call and the called function. If only one of them has it, the function looks for the struct in the wrong place. The C frontend works that out in [`emit/emit_abi.cpp`](../src/compiler/emit/emit_abi.cpp).

Code from clang expects that a `char` or `short` argument is already extended to 32 bits, so rat does that before the call. The IR [doesn't say if an integer is signed](IR.md#types), so by default it's sign-extended. For `unsigned char` and `unsigned short` the C frontend sets `zeroExt` in the `CallAbi`.

Before a variadic call, `al` gets the number of SSE registers that hold arguments. If it's 0, the callee doesn't save them.

#### Encoding

A function without calls often has no frame, which saves the push and pop of `rbp`. It gets one as soon as something has to go on the stack, like a spilled value or a saved `rbx`. x87 code and `setjmp` need one too.

Jumps always use a 32-bit offset, so the encoder can fill it in later without moving any code. A short jump takes 5 or 6 bytes that way instead of 2.

The encodings are in [`x86_forms.inc`](../src/asm/x86/x86_forms.inc), in the notation of the Intel manual, so you can compare the two directly. If you change one, run `make` and then `bin/asm-test` in the repository root. It checks the bytes against a golden file.

#### Object files

`const int limit = 8;` ends up in `.data`. A global only goes to `.rodata` if it's `const` in the [IR](IR.md#globals), like a string literal, and a C variable never is.

Even without `-g` there's an `.eh_frame` section, because `backtrace()` needs it. With `-g` you also get [DWARF 5](../src/backend/target/dwarf.h).

#### Looking at the machine code

[`x86-cfg-emitter`](PASSES.md#tool-passes) prints the machine IR as a graph. Run it before `regalloc` to see virtual registers, or after it to see physical ones:

```bash
bin/cc -c -O1 -fmachine-passes=x86-lower,x86-cfg-emitter file.c -o before.dot
bin/cc -c -O1 -fmachine-passes=x86-lower,regalloc,x86-cfg-emitter file.c -o after.dot
dot -Tsvg after.dot -o after.svg
```

At `-O1`, `x86-peephole` and `x86-layout` still run after `regalloc`, so `after.dot` isn't the final code. To see that, disassemble the object file:

```bash
bin/cc -c -O1 file.c -o file.o && objdump -d -M intel file.o
```
