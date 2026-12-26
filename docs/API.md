## C++ API

If you're writing your own compiler, you can use rat as its backend. You build an [IR](IR.md) graph for each function, and rat optimizes it and writes an x86-64 object file. Here's a small C function to try it with:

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

A `Function` is also the builder for its graph. `buildSumPositive` follows the C code from top to bottom:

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

A pointer in the IR doesn't say what it points to, so for `values[i]` you multiply the index by 4 yourself and ask `load` for an `i32`. There's no greater-than for integers, so `value > 0` becomes `0 < value`.

The `{}` in `createGlobal` is the initial value of `calls`, and the bytes you leave out are zero. For `int* p = &calls` you don't know the address yet, so you add a `Reloc` from [`ir/module.h`](../src/backend/ir/module.h) and the linker fills it in.

### Build and run

There's no library target, so you link your program with the object files that `make` leaves in `build/`. Save the example as `example.cpp` in the repository root and run this there:

```bash
make
objects=$(find build/release/src/base build/release/src/asm build/release/src/backend -name '*.o' ! -name main.o ! -name runner.o)
c++ -std=c++17 -O2 -flto=auto -iquote src/base -iquote src/asm -iquote src/backend -iquote src/linker \
  example.cpp $objects -o example
./example
```

`./example` prints the graph and writes `sum.o`. To call `sumPositive` from C, save this as `main.c`:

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

The IR has no blocks, but a function would be hard to build without them, so the builder has its own. All that's left of them in the printed graph is `v8` and `v27`, the [regions](IR.md#branches) of `header` and `latch`, where two jumps meet.

`jumpif` makes a new block for the false case, and that's where the `jmp(exit)` after the first `jumpif` ends up.

Variables that change in a loop are harder. `index` is 0 in the first iteration, and after that it's whatever `latch` has set. So in `header`, `get(index)` returns `v9`, a [phi](IR.md#branches) that picks one of the two. When you call it, `latch` doesn't have any code yet, so the builder can't know the second value and leaves the phi empty. After the jump from `latch` you call `seal(header)`. Now the builder knows all the jumps to `header` and fills in both values.

`enterBlock` switches to a block and seals it. That's fine for the other blocks, which already have all their jumps when you get there. `header` is still missing the one from `latch`, so you switch to it with `setInsertBlock`, which doesn't seal.

If you forget the `seal`, the phis stay empty and the x86 passes crash. Sealing `header` too early is worse, because the graph is still valid and `verify` prints nothing. With `enterBlock(header)`, the builder would only know the jump from the entry block. `index` would always be 0, and the loop would never end.

`header` can't come from `createBlock`. Until you seal a block like that, the builder throws away every jump and `ret` you put in it, and the `jumpif` would be gone. A `goto` label has the same problem if a later `goto` can jump back to it, so it needs `createLoopHeader` too.

After a `ret` or `jmp` you're still in the same block. A `store` you add there runs anyway, and a `call` can crash the x86 passes. So skip the code after a `return` or `break`, like the C frontend does. If there's a label in it, a `goto` can still get there, so put that code into a new block with `fn->enterBlock(fn->createBlock())`. When the function is done, call `fn->pruneUnreachable()`, because the x86 passes can crash on a block that nothing jumps to.

`switchJump` picks a block by its index, which has to be an `i64`. It doesn't check the range, so with four blocks an index of 7 jumps to a wrong address. Here's the check for an `i32` called `value`:

```cpp
Node* selector = fn->zext(value, i64);
fn->jumpif(fn->compare(Opcode::Ult, selector, fn->constInt(i64, 4)), inRange);
fn->jmp(otherwise);

fn->enterBlock(inRange);
fn->switchJump(selector, cases);
```

The compare has to use `selector`, even though `value` would give the same result. If only the `switchJump` uses `selector`, rat might never compute it, and then the program crashes or jumps to the wrong case.

### Building code

You only give `load` a type and an address, and the builder adds the control and [memory](IR.md#memory) edges. The common operations have their own method in [`ir/function.h`](../src/backend/ir/function.h). There's none for a division, so you call `binary` with `Opcode::SDiv` from [`ir/opcodes.inc`](../src/backend/ir/opcodes.inc).

`total` is only a value in the graph and has no address. For `&total` or an array you need a stack slot from `alloc`. You can ask for 32-byte alignment, but you get 16 and no warning, and a C function that uses AVX can crash on that.

You can `call` a function without declaring it, even if it's in another object file. rat doesn't know if it's variadic, so `varArgs` is `true` by default. That always works and costs one `mov`. With `false`, the call doesn't set [`al`](BACKENDS.md#calling-convention), and `printf` can print 0.000000 for a 2.5.

If you pass an `unsigned char` of 200 as an `i8`, it arrives as 4294967240 in a function that takes an `unsigned`. That's because a call sign-extends an `i8` or `i16` to 32 bits. For an unsigned one you have to set `zeroExt` in the call's `abi`.

The IR has no structs, so a call passes a pointer to one like any other pointer. A C function that expects the whole struct on the stack then reads whatever else is there. To pass it on the stack, or to get one back in two registers, you have to fill in the call's `abi`, like [`emit_call.cpp`](../src/compiler/emit/emit_call.cpp) does. A function of your own that takes or returns a struct like that needs the same in `getAttrs().abi`.

If you write your own `sqrt`, rat might not call it. It has [inline code](../src/backend/pass/emit/x86/x86_lower_call.cpp) for a few names like `sqrt` and `__builtin_va_start`.

`inlineAsm` doesn't assemble its text. rat just won't move loads and stores across it.

For debug info you fill in the structs in [`ir/debug_info.h`](../src/backend/ir/debug_info.h), like [`emit_debug.cpp`](../src/compiler/emit/emit_debug.cpp) does for C. Call `setLoc` whenever the source line changes, with the index that `addLoc` returns and not the line number. `bindVar` shows a variable in the debugger, but it can miss the first value that `declareLocal` sets, so pass that one to `bindDebug`.

### Running passes

The [machine passes](PASSES.md#machine-passes) always run after the IR passes, even if you add them first. They need the `X86Target` and crash with `Generic64`, which has no registers.

If you misspell the [name](PASSES.md) of a pass, `createPass` and `createMachinePass` return `nullptr`. `add` doesn't complain about that, and the program only crashes in `run`.

While you work on a frontend, add `verify` before the other passes. If you leave out the `seal(header)`, it prints this:

```text
sumPositive: v9: Phi has 0 values but its region v8 has 2 predecessors
sumPositive: v18: Phi has 0 values but its region v8 has 2 predecessors
sumPositive: v25: Phi has 0 values but its region v8 has 2 predecessors
```

`verify` only prints the messages. The passes after it run anyway, and a few of the messages are [false alarms](IR.md#rules).

The example uses the passes that the C compiler, `ratcc` (`bin/cc`), runs at `-O1`. At `-O0` it only runs `x86-lower`, `regalloc` and `x86-encode`, with `regalloc` in [local mode](BACKENDS.md#local-mode):

```cpp
MachinePass* regalloc = compile.add(createMachinePass("regalloc", object));
static_cast<RegAllocPass*>(regalloc)->setLocal(true);
```

You can also read a printed graph back in, with `parseText` from [`ir/text_parser.h`](../src/backend/ir/text_parser.h). The text [doesn't hold everything](IR.md#module) though, so a `Reloc` or an `abi` is gone without a message.
