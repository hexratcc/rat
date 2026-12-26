## IR

rat uses [Sea of Nodes](https://en.wikipedia.org/wiki/Sea_of_nodes) for it's IR, if you don't have experience with it I'd recommend checking out [Simple](https://github.com/seaofnodes/simple) before.

### A first function

The following function is `return a + b;` in the [text format](#text-format):

```rs
func add(i32, i32) -> i32 {
  v0 = start : (ctrl, mem, i32, i32)
  v1 = stop : ctrl v7
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = proj : i32  #2 "arg0" of v0
  v5 = proj : i32  #3 "arg1" of v0
  v6 = add : i32 v4, v5
  v7 = return : ctrl v2, v3, v6
}
```

<div align="center"><img src="img/add.svg" width="337"></div>

Each line defines a node with its type and inputs. The `start` node produces control, the memory state at entry and the arguments, and each `proj` selects one of these results. The `return` takes control, the memory state that is visible to the caller, and the return value. The `stop` node collects all `return` nodes of the function.

The arrows in the figure point from a node to its users. Each node also stores a list of its users.

### Edges

An edge carries data (black in the figure), control (red) or memory (blue). Control (`ctrl`) is the path of execution from `start` to a `return`. A memory state (`mem`) represents the contents of memory at one point in the program. Each `store` or `call` takes a memory state and produces a new one, which keeps them in order even if they write to different variables.

Nodes that only compute a value, such as `add`, are called pure. They have no control input, and the [scheduler](BACKENDS.md#schedule) can place them anywhere between their inputs and their users, including outside of a loop. There is therefore no separate pass for loop-invariant code motion.

A `store`, `call` or `return` is placed in the block of its control input, while a `load` can be moved up from there. An integer division has no control input, but it can trap like a `load`. Both are only moved above a branch if the move is known to be [safe](BACKENDS.md#schedule).

### Tuples and projections

A node with several results has a tuple type, such as `(ctrl, mem, i32, i32)` for `start`. A `proj` extracts one element by its index. Control and memory come first, so the arguments start at `#2`.

### Memory

`swap` is `int t = *a; *a = *b; *b = t;` in C:

```rs
func swap(ptr, ptr) -> void {
  v0 = start : (ctrl, mem, ptr, ptr)
  v1 = stop : ctrl v10
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = proj : ptr  #2 "arg0" of v0
  v5 = proj : ptr  #3 "arg1" of v0
  v6 = load : i32 v2, v3, v4
  v7 = load : i32 v2, v3, v5
  v8 = store : mem v2, v3, v4, v7
  v9 = store : mem v2, v8, v5, v6
  v10 = return : ctrl v2, v9
}
```

<div align="center"><img src="img/swap.svg" width="507"></div>

A `load` takes a memory state but does not produce a new one, so the two loads can execute in either order. The stores execute in order, because `v9` takes the state that `v8` produces.

There is no edge that orders `v6` before `v8`, which writes to the same address. Instead, the scheduler places a load before the next store or call in its block that may write to the same address.

An `alloc` produces the address of a stack slot, and a `global` the address of a global variable or a function. Pointer arithmetic is an `add` or `sub` with the pointer first and an offset in bytes second. The offset should be an `i64`. [`verify`](#rules) also accepts an `i32`, but the upper half of its register is [undefined](BACKENDS.md#values-and-registers) on x86-64.

### Branches

`max` is `a < b ? b : a` in C:

```rs
func max(i32, i32) -> i32 {
  v0 = start : (ctrl, mem, i32, i32)
  v1 = stop : ctrl v12
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = proj : i32  #2 "arg0" of v0
  v5 = proj : i32  #3 "arg1" of v0
  v6 = slt : i1 v4, v5
  v7 = if : (ctrl, ctrl) v2, v6
  v8 = proj : ctrl  #0 "then" of v7
  v9 = proj : ctrl  #1 "else" of v7
  v10 = region : ctrl v8, v9
  v11 = phi : i32 v10, v5, v4
  v12 = return : ctrl v10, v3, v11
}
```

<div align="center"><img src="img/max.svg" width="330"></div>

An `if` takes control and an `i1` condition and produces one control value for each of the two paths. A `region` merges control and has one input for each incoming path.

A `phi` selects a value depending on the path that control took to a `region`. Its inputs are the `region` and one value for each path, in the same order. A `phi` of type `mem` merges memory states in the same way.

Neither path contains any code here, so [`simplifycfg`](PASSES.md#ir-passes) replaces the nodes from the `if` to the `phi` with `select : i32 v6, v5, v4` (`v6 ? v5 : v4`), which is lowered to a `cmovl` on x86-64.

A `switch` takes an `i64` index, counted from 0, and transfers control to the `proj` with this index. The index is not checked, and an out-of-range index causes a jump to an arbitrary address. A frontend must emit a [range check](API.md#blocks) before each `switch`, as the C frontend does.

### Loops

`sum` adds the numbers from `0` to `n - 1`:

```rs
func sum(i32) -> i32 {
  v0 = start : (ctrl, mem, i32)
  v1 = stop : ctrl v16
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = proj : i32  #2 "arg0" of v0
  v5 = const : i32  0
  v6 = const : i32  1
  v7 = region : ctrl  loop v2, v12
  v8 = phi : i32 v7, v5, v14
  v9 = phi : i32 v7, v5, v13
  v10 = slt : i1 v8, v4
  v11 = if : (ctrl, ctrl) v7, v10
  v12 = proj : ctrl  #0 "then" of v11
  v13 = add : i32 v9, v8
  v14 = add : i32 v8, v6
  v15 = proj : ctrl  #1 "else" of v11
  v16 = return : ctrl v15, v3, v9
}
```

<div align="center"><img src="img/sum.svg" width="354"></div>

A loop starts at a `region` with the `loop` flag, here `v7`. Control enters it from `v2` and returns to it from `v12` along the back edge. A `continue` in a `while` loop adds another back edge.

The counter `v8` and the sum `v9` change in the loop, so both are phis of this `region`. The two additions have no control input, but they are computed in every iteration because they use the phis.

### Calls

`next` calls `f` and adds 1 to the result:

```rs
func next(i32) -> i32 {
  v0 = start : (ctrl, mem, i32)
  v1 = stop : ctrl v11
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = proj : i32  #2 "arg0" of v0
  v5 = call : (ctrl, mem, i32)  "f" fixed v2, v3, v4
  v6 = proj : ctrl  #0 "ctrl" of v5
  v7 = proj : mem  #1 "mem" of v5
  v8 = proj : i32  #2 "ret" of v5
  v9 = const : i32  1
  v10 = add : i32 v8, v9
  v11 = return : ctrl v6, v7, v10
}
```

<div align="center"><img src="img/call.svg" width="385"></div>

A `call` takes control, a memory state and the arguments, and produces control, a new memory state and the return value. The callee may write to memory, so the `return` takes `v7` and not `v3`. For an indirect call, the function pointer is placed before the arguments.

The `fixed` flag indicates that the callee is not variadic. Omit it if this is not known, so that the backend sets [`al`](BACKENDS.md#calling-convention), which variadic functions such as `printf` require.

The C statement `asm("" ::: "memory")` is represented by an `asm` node. It generates no code, but it takes and produces control and memory like a `call`, so loads and stores are not moved across it.

### Types

The integer types `i1` to `i64` do not specify a sign, so `int` and `unsigned` are both `i32`. Operations that depend on the sign have two opcodes, such as `sdiv` and `udiv`. A `ptr` does not specify what it points to. The type of the value is given by the `load` or `store`.

There are no struct types. A struct with four `int` members is allocated as `[16 x i8]`, while an `int[4]` is a `[4 x i32]`.

`f128` is the C type `long double`. On [x86-64](BACKENDS.md#values-and-registers), it is an 80-bit x87 value that is stored in 16 bytes.

### Rules

The [`verify`](PASSES.md#tool-passes) pass checks the rules of the IR, which are defined in [`pass/verify.cpp`](../src/backend/pass/verify.cpp). For example, it prints `f: v6: binary operands have different types` for an `add` of an `i32` and an `i64`. The message does not stop the compiler.

The condition of a floating-point `select` must be an `flt` or `fgt` of the two `f32` or `f64` values it selects from, because the x86-64 backend only supports their minimum and maximum. Any other condition, including an `fle`, can produce an undefined value and is only reported by `verify`.

Some messages are false positives. For example, a subtraction of two pointers in C is reported as `conversion requires integer source and destination`, and an `extern` variable `e` as `Global references unknown symbol 'e'`. At `-O1`, a `return` inside an `if(0)` is reported as `expects 2..3 inputs but has 0`. To check whether a pass causes a message, run `verify` before it as well.

### Text format

The [`text-emitter`](PASSES.md#tool-passes) pass prints a module as text. `ratcc` (`bin/cc`) prints it to stderr:

```bash
bin/cc -c -ftext-emitter file.c -o /dev/null
bin/cc -c -O1 -ftext-emitter file.c -o /dev/null   # after the passes
```

The [`rat`](RAT_TOOL.md) tool reads this format and can run a pass on a handwritten function. The following module contains a global variable:

```rs
var counter : i32 = "\05"

func bump(i32) -> i32 {
  v0 = start : (ctrl, mem, i32)
  v1 = stop : ctrl v8
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = proj : i32  #2 "arg0" of v0
  v5 = global : ptr  "counter"
  v6 = load : i32 v2, v3, v5
  v7 = add : i32 v6, v4
  v8 = return : ctrl v2, v3, v7
}
```

#### Module

The text does not contain everything in a module, and a C program might not work after it is printed and read back. For example, `int* p = &x;` is printed as a null pointer (`var p : ptr = ""`), and a call through a function pointer as a direct call with an empty name (`""`). Aliases, alignment, debug info, the call ABI and `static` are also lost.

The functions of a handwritten module should not share node ids. The parser keeps the ids of earlier functions, so an id that is not yet defined can refer to a node of an earlier function. This also happens with some text printed at `-O1`, where new nodes are below their users. `verify` reports these cases.

A comment starts with `;` and must be on its own line. For example, a `v4` in a comment on the line of a `call` is parsed as another argument.

#### Globals

The initial value of a global is a string of bytes, starting at the lowest address. Missing bytes are zero, so `counter` is 5. Double quotes, backslashes and all bytes that are not printable ASCII are written in hexadecimal.

A `const` global is read-only, for example a string literal. A C variable is always a `var`, even if it is declared `const`.

#### Functions

A function can be marked as `noinline`, and its parameters as `restrict`:

```rs
func copy(ptr restrict, ptr) -> void noinline {
```

`noinline` prevents the [`inline`](PASSES.md#ir-passes) pass from inlining the function. `restrict` has the same meaning as in C.

#### Nodes

The opcodes are defined in [`ir/opcodes.inc`](../src/backend/ir/opcodes.inc). Some nodes have additional data, such as the function name of a `call`. The following example shows a few others. `v6` is a vector of four `i32`, which only the [`slp`](PASSES.md#ir-passes) pass creates:

```rs
  v7 = alloc : ptr  [2 x i32]
  v8 = load : i32  volatile v2, v3, v7
  v9 = add : i32  nsw v8, v5
  ; the bits of 1.5
  v10 = const : f64  4609434218613702656
  v11 = extract : i32  #1 v6
  ; reverses the four lanes of v6
  v12 = shuffle : <4 x i32>  #291 v6, v6
```

The C frontend sets `nsw` (no signed wrap) on signed `add`, `sub` and `mul` nodes, because signed overflow is undefined in C. With `nsw`, `slp` can determine that `a[i + 1]` is adjacent to `a[i]` if `i` is an `int`. The functions earlier on this page omit the flag.

A floating-point constant is printed as its IEEE bits in decimal. For example, an `f32` of 1.0 is 1065353216. An `f128` is printed as the bits of an `f64`.

The 291 of the `shuffle` is 0x0123, with one digit for each lane of the result and lane 0 on the right. With four lanes, the digits 0 to 3 select a lane of the first input, and 4 to 7 a lane of the second.

Neither the parser nor `verify` reports duplicate ids or misspelled flags, so a `load` with `volatle` is not volatile. If the `stop` line is missing, the parser creates a `stop` without any `return`, which `verify` reports.

Nodes are renumbered when they are read, so the ids in the messages of `rat -verify` refer to the output and not to the input file.
