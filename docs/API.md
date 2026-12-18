## C++ API

This page builds one [IR](IR.md) function with the C++ API, runs passes on it and writes an x86-64 object file. The function has arithmetic, a loop, a branch, a load from a pointer and a load and store on a global. It matches this C code:

```c
int calls = 0;

int sumPositive(int* values, int n) {
  int total = 0;
  for(int i = 0; i < n; i++) {
    int value = values[i];
    if(value > 0) total += value;
  }
  calls = calls + 1;
  return total;
}
```

### Example

```cpp
#include "rat.h"

#include <fstream>
#include <iostream>

using namespace rat;

void buildSumPositive(Module& mod) {
  Type* i32 = mod.getInt(32);
  Type* i64 = mod.getInt(64);
  mod.createGlobal("calls", i32, false, {});
  Function* fn = mod.createFunction("sumPositive", {mod.getPtr(), i32}, i32);
  Node* values = fn->param(0);
  Node* count = fn->param(1);

  // locals, the builder places the phis
  Function::Var total = fn->declareLocal("total", fn->constInt(i32, 0));
  Function::Var index = fn->declareLocal("i", fn->constInt(i32, 0));

  Function::Block* header = fn->createLoopHeader();
  Function::Block* body = fn->createBlock();
  Function::Block* positive = fn->createBlock();
  Function::Block* latch = fn->createBlock();
  Function::Block* exit = fn->createBlock();

  // loop while i < n
  fn->jmp(header);
  fn->setInsertBlock(header);
  fn->jumpif(fn->compare(Opcode::Slt, fn->get(index), count), body);
  fn->jmp(exit);

  // value = values[i]
  fn->enterBlock(body);
  Node* wideIndex = fn->convert(Opcode::SExt, fn->get(index), i64);
  Node* byteOffset = fn->mul(wideIndex, fn->constInt(i64, 4));
  Node* value = fn->load(i32, fn->add(values, byteOffset));
  fn->jumpif(fn->compare(Opcode::Slt, fn->constInt(i32, 0), value), positive);
  fn->jmp(latch);

  // total += value
  fn->enterBlock(positive);
  fn->set(total, fn->add(fn->get(total), value));
  fn->jmp(latch);

  // i++, then back to the header
  fn->enterBlock(latch);
  fn->set(index, fn->add(fn->get(index), fn->constInt(i32, 1)));
  fn->jmp(header);
  fn->seal(header);

  // calls = calls + 1
  fn->enterBlock(exit);
  Node* calls = fn->global("calls");
  Node* callsPlusOne = fn->add(fn->load(i32, calls), fn->constInt(i32, 1));
  fn->store(calls, callsPlusOne);
  fn->ret(fn->get(total));
}

int main() {
  Module mod;
  buildSumPositive(mod);

  // check the graph and print it
  Generic64 generic;
  PassManager print(generic);
  print.add(createPass("verify", std::cerr));
  print.add(createPass("text-emitter", std::cout));
  print.run(mod);

  // -O1, then the x86 passes write an ELF object
  std::ofstream object("sum.o", std::ios::binary);
  X86Target x86;
  PassManager compile(x86);
  for(const String& name : defaultOptPipeline()) compile.add(createPass(name, std::cerr));
  const C8* machinePasses[] = {"x86-lower", "regalloc", "x86-peephole", "x86-layout", "x86-encode"};
  for(const C8* name : machinePasses) compile.add(createMachinePass(name, object));
  compile.run(mod);
}
```

### Build and run

There is no library target. Build rat, then link `example.cpp` against the rat object files. Run this from the repository root:

```bash
make
objects=$(find build/release/src/base build/release/src/asm build/release/src/backend -name '*.o' ! -name main.o ! -name runner.o)
c++ -std=c++17 -O2 -flto=auto -iquote src/base -iquote src/asm -iquote src/backend -iquote src/linker \
  example.cpp $objects -o example
./example
```

`./example` prints the IR graph and writes `sum.o`. Call `sumPositive` from C:

```c
#include <stdio.h>

extern int calls;
int sumPositive(int* values, int n);

int main(void) {
  int values[] = {3, -1, 4, -1, 5};
  int total = sumPositive(values, 5) + sumPositive(values, 0);
  printf("%d %d\n", total, calls); // prints 12 2
}
```

```bash
cc main.c sum.o -o main && ./main
```

<details><summary>Printed graph, before the passes</summary>

```rs
var calls : i32 = ""

func sumPositive(ptr, i32) -> i32 {
  v0 = start : (ctrl, mem, ptr, i32)
  v1 = stop : ctrl v38
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = proj : ptr  #2 "arg0" of v0
  v5 = proj : i32  #3 "arg1" of v0
  v6 = const : i32  0
  v7 = const : i32  0
  v8 = region : ctrl  loop v2, v27
  v9 = phi : i32 v8, v7, v30
  v10 = slt : i1 v9, v5
  v11 = if : (ctrl, ctrl) v8, v10
  v12 = proj : ctrl  #0 "then" of v11
  v13 = proj : ctrl  #1 "else" of v11
  v14 = sext : i64 v9
  v15 = const : i64  4
  v16 = mul : i64 v14, v15
  v17 = add : ptr v4, v16
  v18 = phi : mem v8, v3, v3
  v19 = load : i32 v12, v3, v17
  v20 = const : i32  0
  v21 = slt : i1 v20, v19
  v22 = if : (ctrl, ctrl) v12, v21
  v23 = proj : ctrl  #0 "then" of v22
  v24 = proj : ctrl  #1 "else" of v22
  v25 = phi : i32 v8, v6, v32
  v26 = add : i32 v25, v19
  v27 = region : ctrl v24, v23
  v28 = const : i32  1
  v29 = phi : i32 v27, v9, v9
  v30 = add : i32 v9, v28
  v31 = phi : mem v27, v3, v3
  v32 = phi : i32 v27, v25, v26
  v33 = global : ptr  "calls"
  v34 = const : i32  1
  v35 = load : i32 v13, v3, v33
  v36 = add : i32 v35, v34
  v37 = store : mem v13, v3, v33, v36
  v38 = return : ctrl v13, v37, v25
}
```

</details>

The builder can leave unused [phis](IR.md#branches), like `v18`, `v29` and `v31`. The passes remove them.

### Module and function

- `Module` owns the types, globals and functions. It has type getters such as `getInt`, `getFloat`, `getPtr` and `getArray`.
- `createGlobal(name, type, isConst, bytes, relocs)` adds a global. Missing bytes are zero. A `Reloc` puts the address of a symbol plus an addend at a byte offset. For aliases, linkage and alignment, see [`ir/module.h`](../src/backend/ir/module.h).
- `createFunction(name, params, ret)` adds a function with its [`start` and `stop`](IR.md#a-first-function) nodes and an entry block. `ret` is `nullptr` for `void`.
- `fn->param(i)` is the [projection](IR.md#tuples-and-projections) of argument `i`.
- `fn->getAttrs()` holds the function attributes, such as `linkage`, `noInline` and `variadic`. See `FunctionAttrs` in [`ir/function.h`](../src/backend/ir/function.h).

### Blocks

A block is a place to emit code. It becomes [control nodes](IR.md#edges) in the graph.

- `createBlock()`: a new block.
- `createLoopHeader()`: a new loop header block. You can emit into it before its back edge exists.
- `jmp(block)`: ends the current block with a jump.
- `jumpif(cond, block)`: jumps to `block` if `cond` is 1. Otherwise it goes on in a new block, and you keep emitting there.
- `switchJump(sel, blocks)`: jumps to `blocks[sel]`. `sel` must be in range.
- `seal(block)`: says `block` gets no more incoming jumps. This finishes its phis.
- `setInsertBlock(block)`: makes `block` the current block.
- `enterBlock(block)`: `seal(block)`, then `setInsertBlock(block)`.

Seal each block after the last jump to it. For a loop header, the last jump is the back edge from the latch, the block that jumps back to the header.

### Building code

The builder works like a simple frontend. You emit code into the current block, and the builder makes the graph.

- **Values.** `constInt`, `constFloat`, `add`, `mul`, `binary(op, a, b)`, `compare(op, a, b)`, `convert(op, value, type)` and the other helpers make data nodes. See [`ir/function.h`](../src/backend/ir/function.h).
- **Locals.** `declareLocal(name, init)` makes a variable with a first value. `newVar(name, type)` makes one without a value. `set` writes a variable and `get` reads it. The builder places all phis.
- **Memory.** `load` and `store` take an optional `isVolatile`. `alloc(type, align)` makes a stack slot. `global(name)` gives the address of a global. `stackAlloc`, `stackSave` and `stackRestore` are for stack memory with a size known only at run time. The builder keeps the current [memory state](IR.md#memory), so each load and store gets the right memory input.
- **Calls.** `call(callee, retType, args, varArgs, abi, target)` gives the return value, or `nullptr` for `void`. `varArgs` defaults to `true`. Give `false` for a fixed argument list. For an indirect call, give an empty `callee` and the function pointer as `target`. `abi` describes struct arguments and returns (`CallAbi` in [`ir/node.h`](../src/backend/ir/node.h)). `inlineAsm(text, args)` adds an [`asm`](IR.md#calls) node. It makes no code.
- **Special callees.** The x86 lowering makes inline code for some callees, such as `sqrt` and `__builtin_va_start`. See [`x86_lower_call.cpp`](../src/backend/pass/emit/x86/x86_lower_call.cpp).
- **Return.** `ret(value)`, with `nullptr` for `void`.
- **Debug info.** `Module::setDebugInfo` and `fn->setDebug` add debug info. See [`ir/debug_info.h`](../src/backend/ir/debug_info.h) and its use in the C frontend `ratcc` in [`emit_debug.cpp`](../src/compiler/emit/emit_debug.cpp).

### Running passes

- `PassManager pm(target)` runs the passes you add. See [how passes run](PASSES.md#how-passes-run) for the order. The target is a `TargetInfo`, which gives the registers. Use `Generic64` for IR passes only, and `X86Target` when you also run the x86 passes.
- `createPass(name, out)` and `createMachinePass(name, out)` make a pass from its name. They return `nullptr` for an unknown name, so check the result before `add`. Passes that print, such as `text-emitter`, write to `out`. `x86-encode` writes the ELF object to `out`.
- `defaultOptPipeline()` is the `-O1` IR pass list. [Pipeline](PASSES.md#pipeline) gives the `-O0` and `-O1` pass lists.
- At `-O0`, `ratcc` calls `setLocal(true)` on the `RegAllocPass` (see [local mode](BACKENDS.md#local-mode)).
- `parseText(text, mod, errors)` in `ir/text_parser.h` reads a module in the [text format](IR.md#text-format).

See [passes](PASSES.md) for all pass names, and [writing a pass](PASSES.md#writing-a-pass) to make your own.
