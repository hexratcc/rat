## C++ API

The C++ API lets other compilers use rat as a backend. A frontend builds an [IR](IR.md) graph for each function, and rat optimizes the graphs and writes an x86-64 object file. The following C code is used as an example:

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

A `Function` holds the graph of a function and is also its builder. `buildSumPositive` follows the order of the C code:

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

Pointers in the IR do not specify what they point to, so for `values[i]` the index must be multiplied by 4 and `load` must be given the type `i32`. Integers have no greater-than comparison, so `value > 0` is built as `0 < value`.

The `{}` argument of `createGlobal` is the initial value of `calls`, and missing bytes are zero. Initial values that contain an address, such as `int* p = &calls`, need a `Reloc` from [`ir/module.h`](../src/backend/ir/module.h), which the linker resolves.

### Build and run

There is no library target, so programs are linked with the object files that `make` writes to `build/`. Save the example as `example.cpp` in the repository root and run these commands there:

```bash
make
objects=$(find build/release/src/base build/release/src/asm build/release/src/backend -name '*.o' ! -name main.o ! -name runner.o)
c++ -std=c++17 -O2 -flto=auto -iquote src/base -iquote src/asm -iquote src/backend -iquote src/linker \
  example.cpp $objects -o example
./example
```

`./example` prints the graph and writes `sum.o`. The following `main.c` calls `sumPositive` from C:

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

### Blocks

The builder emits code into blocks, which do not exist in the IR. In the printed graph, only the [regions](IR.md#branches) of `header` and `latch` remain (`v8` and `v27`), because two jumps meet there.

`jumpif` creates a block for the false case and switches to it. This block contains the `jmp(exit)` of the example.

A variable that changes in a loop is represented by a [phi](IR.md#branches) in the loop header. In `header`, `get(index)` returns the phi `v9`, which selects 0 in the first iteration and the value from `latch` in later ones. This phi is empty until `seal(header)` adds both values. Call `seal` after the jump from `latch`, when all jumps to `header` exist.

`enterBlock` switches to a block and seals it, so all jumps to the block must exist. `setInsertBlock` does not seal the block and is used for `header`, because the jump from `latch` is added later.

If `seal` is missing, the phis stay empty and the machine passes crash. With `enterBlock(header)`, `header` would be sealed too early, so the values from `latch` would be ignored and `index` would always be 0. `verify` does not report this, because the graph is valid.

Create loop headers with `createLoopHeader`, because a block from `createBlock` discards every jump and `ret` that is emitted into it before it is sealed. The same applies to a `goto` label if a later `goto` can jump back to it.

`ret` and `jmp` do not switch to another block. A `store` after them is still executed, and a `call` can crash the machine passes. Skip the code after a `return` or `break`, as the C frontend does. If it contains a label, place this code in a new block with `fn->enterBlock(fn->createBlock())`. When the function is complete, call `fn->pruneUnreachable()`, because the machine passes can crash on a block without predecessors.

`switchJump` jumps to the block at an `i64` index. The index is not checked, and an out-of-range index causes a jump to an arbitrary address. For an `i32` named `value` and four blocks, the range check is:

```cpp
Node* selector = fn->zext(value, i64);
fn->jumpif(fn->compare(Opcode::Ult, selector, fn->constInt(i64, 4)), inRange);
fn->jmp(otherwise);

fn->enterBlock(inRange);
fn->switchJump(selector, cases);
```

Use `selector` and not `value` in the comparison. If `selector` is only used by `switchJump`, it might not be computed, and the program crashes or jumps to the wrong case.

### Building code

Common operations have their own method in [`ir/function.h`](../src/backend/ir/function.h). For example, `load` takes a type and an address, and the builder adds the control and [memory](IR.md#memory) edges. A division has no method and is built with `binary` and `Opcode::SDiv` from [`ir/opcodes.inc`](../src/backend/ir/opcodes.inc).

Variables such as `total` are values in the graph and have no address. Arrays and variables whose address is taken need a stack slot from `alloc`. An alignment above 16 is reduced to 16 without a warning, which can crash a C function that uses AVX.

`call` does not require a declaration of the callee. By default, the callee is treated as variadic, which is always correct and costs one `mov`. If `varArgs` is `false`, the call does not set [`al`](BACKENDS.md#calling-convention), which variadic functions such as `printf` require.

A call sign-extends `i8` and `i16` arguments to 32 bits. For unsigned arguments, set `zeroExt` in the `abi` of the call.

The IR has no struct types, and a pointer to a struct is passed like any other pointer. To pass a struct on the stack or to return one in two registers, set the `abi` of the call as in [`emit_call.cpp`](../src/compiler/emit/emit_call.cpp). Functions that take or return such a struct need the same in `getAttrs().abi`.

Calls to a few functions, such as `sqrt` and `__builtin_va_start`, are replaced with [inline code](../src/backend/pass/emit/x86/x86_lower_call.cpp), so a user-defined `sqrt` might not be called.

`inlineAsm` does not assemble its text and is only a barrier for loads and stores.

Debug info is described by the structs in [`ir/debug_info.h`](../src/backend/ir/debug_info.h), which [`emit_debug.cpp`](../src/compiler/emit/emit_debug.cpp) fills in for C. Call `setLoc` for each new source line with the index returned by `addLoc`. `bindVar` makes a variable visible in the debugger, but it can miss the initial value given to `declareLocal`. This value must be passed to `bindDebug`.

### Running passes

The [machine passes](PASSES.md#machine-passes) always run after the IR passes, even if they are added first. They require the `X86Target` and crash with `Generic64`, which has no registers.

`createPass` and `createMachinePass` return `nullptr` if there is no pass with the given [name](PASSES.md). `add` does not check for this, and `run` crashes on a null pass.

During the development of a frontend, `verify` should be added before the other passes. If `seal(header)` is missing, it prints the following:

```text
sumPositive: v9: Phi has 0 values but its region v8 has 2 predecessors
sumPositive: v18: Phi has 0 values but its region v8 has 2 predecessors
sumPositive: v25: Phi has 0 values but its region v8 has 2 predecessors
```

`verify` only prints messages and does not stop the following passes. Some of the messages are [false positives](IR.md#rules).

The example uses the same passes as the C compiler, `ratcc` (`bin/cc`), at `-O1`. At `-O0`, `ratcc` only runs `x86-lower`, `regalloc` and `x86-encode`, with `regalloc` in [local mode](BACKENDS.md#local-mode):

```cpp
MachinePass* regalloc = compile.add(createMachinePass("regalloc", object));
static_cast<RegAllocPass*>(regalloc)->setLocal(true);
```

`parseText` from [`ir/text_parser.h`](../src/backend/ir/text_parser.h) reads a printed graph back into a module. The text [does not contain everything](IR.md#module), and a `Reloc` or an `abi` is lost without a message.
