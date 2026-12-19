## IR

rat keeps each function as one [Sea of Nodes](https://en.wikipedia.org/wiki/Sea_of_nodes) graph, with no basic blocks and no instruction list. A node is one operation. Its inputs are edges to the nodes whose results it uses. Each node also lists its users, the nodes that use it as an input. Only the input edges give the order of the code.

The figures come from the [graph-emitter](PASSES.md#tool-passes) pass. Each box is a node. The top row names the input slots. The middle row shows the id, opcode and part of the payload. The bottom row shows the type. A [tuple](#tuples-and-projections) type gets one cell per element, named by its `proj` label if there is one. An arrow goes from a node to each user. [`img/gen.sh`](img/gen.sh) renders each figure from its `.rat` file in [`img/`](img/). The [text format](#text-format) section explains the syntax of these files.

### Edges

An edge has the type of the value it carries. There are three kinds. Each item gives the type in parentheses and the edge color in the figures.

- **data** (`i32`, `f64`, `ptr`, ...), black: a value.
- **control** (`ctrl`), red: the path of execution, from `start` through `if` and `region` to `return`.
- **memory** (`mem`), blue: the state of all memory. The blue edges order the memory operations.

Most nodes, like `add`, are pure. They only compute a value and have no control input. They can run anywhere their inputs are ready. The [scheduler](BACKENDS.md#schedule) picks the place. Nodes such as `load`, `store`, `call` and `return` take a control input. The scheduler builds blocks from the control nodes. Stores, calls and returns stay in the block of their control input. A load can move to an earlier block.

### A first function

`add` returns the sum of its two arguments.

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

- `start` is the entry. It gives one tuple of control, the memory at entry and the arguments. Each `proj` takes one element, see [tuples](#tuples-and-projections).
- `return` takes control, memory and the return value.
- `stop` collects all `return` nodes.

### Tuples and projections

A node with more than one result has a tuple type. A `proj` takes element `#N` of it. The label in quotes is only for the reader. These are the tuple elements of each node.

- `start`: `ctrl`, `mem`, then one element per argument.
- `if`: `ctrl` "then" (#0), `ctrl` "else" (#1).
- `switch`: one `ctrl` per case.
- `call`: `ctrl`, `mem`, then the return value if there is one.
- `asm`: `ctrl`, `mem`.

### Memory

`swap` exchanges the values at two pointers.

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

- A `load` takes control, a memory state and an address. It makes no new state. Both loads read `v3`, so they can run in any order.
- A `store` takes control, a memory state, an address and a value. It gives the next state. The second store reads `v8`, so it runs after the first.
- `return` takes the last state `v9`. This keeps the stores alive.

Addresses are plain `ptr` values. `alloc` gives a pointer to a stack slot. `global` gives the address of a global or a function. For now, `verify` reports a function name in `global` as an unknown symbol. Pointer math is `add` or `sub` with the `ptr` first and an integer byte offset second.

### Branches

`max` returns the larger of its two arguments.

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

- `if` takes control and an `i1` condition. Control goes to "then" when the condition is 1, else to "else".
- `region` merges control. It has one input per incoming control edge.
- `phi` merges values. Input 0 is the `region`, then one value per region input, in the same order. Here `v5` comes from "then" (`v8`) and `v4` from "else" (`v9`).
- A `phi` of type `mem` merges memory.

`switch` works like `if` with more cases. It takes control and an integer. Control goes to the projection with that number. The integer must be in range.

[simplifycfg](PASSES.md#ir-passes) turns this if-else diamond into one [`select`](#opcodes).

### Loops

`sum` adds the numbers `0` to `n - 1`.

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

A loop starts at a `region` with the `loop` flag. Input 0 comes from before the loop. The other inputs are back edges, one per place that jumps back, like a `continue`. The phis of this region are the loop variables. Here `v8` is the counter and `v9` is the sum. The red edge from `v12` to `v7` closes the loop.

### Calls

`next` calls `f` and adds 1 to the result.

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

A `call` takes control, memory and the arguments. The function pointer of an indirect call comes after memory. The payload `"f" fixed` names the callee and marks the call as not variadic, see [text format](#nodes).

`asm` takes and gives control and memory like a call, but makes no code. Passes cannot move memory operations across it.

### Types

The module keeps one copy of each type (see [`ir/type.h`](../src/backend/ir/type.h)), so equal types are the same `Type*`. The text form of each type is in parentheses.

- **integer** (`i1`, `i8`, `i16`, `i32`, `i64`): no sign, the opcode says signed or unsigned. A bool is `i1`.
- **float** (`f32`, `f64`, `f128`): `f128` holds a C `long double`. [x86-64](BACKENDS.md#values-and-registers) shows how it is compiled.
- **pointer** (`ptr`): one pointer type, 64 bits.
- **vector** (`<4 x i32>`): made by [slp](PASSES.md#ir-passes).
- **array** (`[4 x i32]`): only as the type of a stack slot (`alloc`) or a global.
- **tuple** (`(ctrl, mem, i32)`): see [tuples](#tuples-and-projections).
- **control** (`ctrl`).
- **memory** (`mem`).

### Opcodes

[`ir/opcodes.inc`](../src/backend/ir/opcodes.inc) is the full list, with the inputs of each opcode. Each item below gives a group, its opcodes and their inputs.

- **control**: `start` `stop` `return` `region` `if` `switch` `proj` `phi`. Inputs: see [branches](#branches) and [loops](#loops).
- **constant**: `const`. Inputs: none, the value is in the node.
- **integer**: `add` `sub` `mul` `sdiv` `udiv` `srem` `urem` `and` `or` `xor` `shl` `lshr` `ashr` `rotl` `rotr`. Inputs: 2.
- **float**: `fadd` `fsub` `fmul` `fdiv`. Inputs: 2.
- **unary**: `neg` `not` `clz` `ctz` `popcnt` `bswap` `fneg` `fsqrt` `fabs`. Inputs: 1.
- **compare**: `eq` `ne` `slt` `sle` `ult` `ule`, `feq` `fne` `flt` `fle` `fgt` `fge`. Inputs: 2. The result is `i1`, or a lane mask for vectors.
- **convert**: `trunc` `sext` `zext` `sitofp` `uitofp` `fptosi` `fptoui` `fpext` `fptrunc`. Inputs: 1. The node type is the target type.
- **choice**: `select`. Inputs: condition, true value, false value.
- **memory**: `load` `store`. Inputs: ctrl, mem, address (and value).
- **address**: `global` `alloc`. Inputs: none, the symbol or slot type is in the node.
- **call**: `call` `asm`. Inputs: ctrl, mem, arguments.
- **stack**: `stackalloc` `stacksave` `stackrestore`, for stack space with a run-time size, like a C VLA. Inputs: ctrl, mem (and size or saved pointer).
- **vector**: `splat` `extract` `pack` `shuffle`. Inputs: `splat` one scalar, `extract` one vector, `pack` one scalar per lane, `shuffle` two vectors.

There is no integer `gt` or `ge`. Swap the operands of `slt`, `sle`, `ult` or `ule`.

### Rules

The [verify](PASSES.md#tool-passes) pass checks the graph. These are the main rules. [`pass/verify.cpp`](../src/backend/pass/verify.cpp) has all of them.

- Each input of a node lists the node as a user, and each user lists the node as an input.
- No input is null or a node of another function.
- Each opcode has the right number of inputs, with control, memory and data in the right places.
- Types match: a binary node and its first operand, the return value and the return type of the function, a `proj` and its tuple element.
- A `phi` has one value per input of its `region`.
- There is exactly one `start` and one `stop`. `stop` collects exactly the `return` nodes of the function, and there is at least one `return`.
- A float `select` must be an `f32` or `f64` min or max. Its condition is an `flt` or `fgt` of its two values.

### Text format

The text format is the readable form of a module. The [text-emitter](PASSES.md#tool-passes) pass prints it, and `parseText` in [`ir/text_parser.h`](../src/backend/ir/text_parser.h) reads it back.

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

A module is a list of globals and functions. A line that starts with `;` is a comment. Do not put a comment at the end of a line. The parser reads each `vN` in such a comment as an input.

The text format does not keep:

- linkage (all symbols become external)
- relocations and aliases in globals
- alignment
- the variadic flag of a function
- the call ABI
- debug info

An indirect call prints with an empty callee `""`, and the parser reads it back as a direct call.

#### Globals

```rs
var NAME : TYPE = "BYTES"
const NAME : TYPE = "BYTES"
```

`var` is writable data and `const` is read-only. The string holds the first bytes of the global. Printable ASCII other than `"` and `\` appears as is. Every other byte is `\HH` in hex. The rest of the global is zero. Trailing zero bytes are not printed. So `var counter : i32 = "\05"` is the 32-bit value 5, and `var buf : [64 x i8] = ""` is 64 zero bytes.

#### Functions

```rs
func NAME(PARAM, ...) -> RET {
  NODE
  ...
}
```

- `RET` is a type or `void`. `noinline` after it stops [inline](PASSES.md#ir-passes) from copying this function into a caller.
- A parameter type can end in `restrict`, like `ptr restrict`. It works like C `restrict`. [loadcanon](PASSES.md#ir-passes), [slp](PASSES.md#ir-passes) and the scheduler use it.

#### Nodes

```rs
vN = OPCODE : TYPE PAYLOAD INPUTS
```

- `vN` is the node id. Ids must be unique in the function, but the parser does not check this. Ids can be in any order. A node can use a node that comes later in the text.
- `TYPE` is written as in [types](#types).
- `PAYLOAD` is only on some opcodes, see below.
- `INPUTS` is a comma-separated list of ids, in input order.
- A cycle must go through a `region` or a `phi`.
- The parser gives the nodes new ids, so ids can change after a parse and print.
- The parser always makes the `start` node and its `ctrl` and `mem` projections. To use them as inputs, write the `start`, `proj #0` and `proj #1` lines to give them ids.
- The `stop` line lists the `return` nodes. Without it, the returns are not connected to `stop`.

The payloads are:

- `const`: the value, as a signed 64-bit decimal. A float is its IEEE bits (`f32` bits for `f32`, `f64` bits for `f64` and `f128`), so `-1.5` is `-4613937818241073152`. For example, `const : f64  4609434218613702656` is `1.5`.
- `proj`: `#index`, a label in quotes (optional, no spaces), `of` and the producer. For example, `proj : ctrl  #0 "then" of v7`.
- `region`: `loop` for the start of a loop. For example, `region : ctrl  loop v2, v12`.
- `load`, `store`: `volatile`. For example, `load : i32  volatile v2, v3, v4`.
- `add`, `sub`, `mul`, `shl`: `nsw`, no signed wrap. For example, `add : i32  nsw v5, v6`.
- `call`: the callee in quotes, then `fixed` if the call is not variadic. For example, `call : (ctrl, mem, i32)  "f" fixed v2, v3, v4`.
- `global`: the symbol in quotes. For example, `global : ptr  "counter"`.
- `alloc`: the type of the stack slot. For example, `alloc : ptr  [2 x i32]`.
- `asm`: the template in quotes, escaped like the bytes of a [global](#globals). For example, `asm : (ctrl, mem)  "" v2, v3, v6`.
- `extract`, `shuffle`: `#lane` for `extract`, `#selector` for `shuffle`. For example, `extract : i32  #1 v9`.

#### Errors

The parser stops at the first error and prints it with the line number:

```text
parse error (line 11): unknown mnemonic 'addd'
rat: parse error
```

For an input that does not exist or a cycle that does not go through a `region` or a `phi`, the line is the closing `}` of the function. The parser does not check the [graph rules](#rules). Use `rat -verify` for that.
