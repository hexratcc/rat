# IR

rat keeps each function as one [Sea of Nodes](https://en.wikipedia.org/wiki/Sea_of_nodes) graph. There are no basic blocks and no instruction list. A node is one operation. Its inputs are edges to the nodes whose results it uses. Each node keeps a list of its users, the nodes that have it as an input. Only the input edges give the order of the code.

The figures come from the [graph-emitter](../passes/README.md#graph-emitter) pass. Each box is a node. The top row names the input slots. The next row shows the id, the opcode, part of the payload and the type. A [tuple](#tuples-and-projections) type gets a row of its own, with one cell per element, named by the label of its `proj` when there is one. An arrow goes from a node to a node that uses it. [`img/gen.sh`](../img/gen.sh) renders each figure from its `.rat` file in [`img/`](../img/). To fit bigger text in the same height, it puts the type in the row of the opcode. `rat -emit dot` gives the type a row of its own. [Text format](text-format.md) explains the syntax.

## Edges

An edge has the type of the value it carries. There are three kinds. Each item gives the type in parentheses and the edge color in the figures.

- **data** (`i32`, `f64`, `ptr`, ...), black: a value.
- **control** (`ctrl`), red: the path of execution, from `start` through `if` and `region` to `return`.
- **memory** (`mem`), blue: the state of all memory. The blue edges order the memory operations.

Most nodes, like `add`, are pure. They only compute a value. They have no control input and can run at any place where their inputs are ready. The [scheduler](../backends/README.md#schedule) picks that place. Nodes such as `load`, `store`, `call` and `return` take a control input. The scheduler builds blocks from the control nodes. Stores, calls and returns stay in the block of their control input. A load can move to an earlier block.

## A first function

`add` returns the sum of its two arguments.

<!-- figure height is 32 + 19.72 px per code line, the height of a GitHub code block -->
<img src="../img/add.svg" height="229" align="right">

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

<br clear="right">

- `start` is the entry. It gives one tuple of control, the memory at entry and the arguments. Each `proj` takes one element, see [tuples](#tuples-and-projections).
- `return` takes control, memory and the return value.
- `stop` collects all `return` nodes.

## Tuples and projections

A node with more than one result has a tuple type. A `proj` takes element `#N` of it. The label in quotes is only for the reader. These are the tuple elements of each node.

- `start`: `ctrl`, `mem`, then one element per argument.
- `if`: `ctrl` "then" (#0), `ctrl` "else" (#1).
- `switch`: one `ctrl` per case.
- `call`: `ctrl`, `mem`, then the return value if there is one.
- `asm`: `ctrl`, `mem`.

## Memory

`swap` exchanges the values at two pointers.

<img src="../img/swap.svg" height="288" align="right">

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

<br clear="right">

- A `load` takes control, a memory state and an address. It makes no new state. Both loads read `v3`, so they can run in any order.
- A `store` takes control, a memory state, an address and a value. It gives the next state. The second store reads `v8`, so it runs after the first.
- `return` takes the last state `v9`. This keeps the stores alive.

Addresses are plain `ptr` values. `alloc` gives a pointer to a stack slot. `global` gives the address of a global or a function. For now, `verify` reports a function name in `global` as an unknown symbol. Pointer math is `add` or `sub` with the `ptr` first and an integer byte offset second.

## Branches

`max` returns the larger of its two arguments.

<img src="../img/max.svg" height="328" align="right">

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

<br clear="right">

- `if` takes control and an `i1` condition. Control goes to "then" when the condition is 1, else to "else".
- `region` merges control. It has one input per incoming control edge.
- `phi` merges values. Input 0 is the `region`, then one value per region input, in the same order. Here `v5` comes from "then" (`v8`) and `v4` from "else" (`v9`).
- A `phi` of type `mem` merges memory.

`switch` works like `if` with more cases. It takes control and an integer. Control goes to the projection with that number. The integer must be in range.

[simplifycfg](../passes/README.md#simplifycfg) turns this if-else diamond into one [`select`](#opcodes).

## Loops

`sum` adds the numbers `0` to `n - 1`.

<img src="../img/sum.svg" height="407" align="right">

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

<br clear="right">

A loop starts at a `region` with the `loop` flag. Input 0 comes from before the loop. The other inputs are back edges, one per place that jumps back, like a `continue`. The phis of this region are the loop variables. Here `v8` is the counter and `v9` is the sum. The red edge from `v12` to `v7` closes the loop.

## Calls

`next` calls `f` and adds 1 to the result.

<img src="../img/call.svg" height="308" align="right">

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

<br clear="right">

A `call` takes control, memory and the arguments. The function pointer of an indirect call comes after memory. The payload `"f" fixed` names the callee and marks the call as not variadic, see [text format](text-format.md#nodes).

`asm` takes and gives control and memory like a call, but makes no code. Passes cannot move memory operations across it.

## Types

The module keeps one copy of each type, so equal types are the same `Type*`. See [`ir/type.h`](../../src/backend/ir/type.h). The text form of each type is in parentheses.

- **integer** (`i1`, `i8`, `i16`, `i32`, `i64`): no sign, the opcode says signed or unsigned. A bool is `i1`.
- **float** (`f32`, `f64`, `f128`): `f128` holds a C `long double`. [x86-64](../backends/x86.md#values-and-registers) shows how it is compiled.
- **pointer** (`ptr`): one pointer type, 64 bits.
- **vector** (`<4 x i32>`): made by [slp](../passes/README.md#slp).
- **array** (`[4 x i32]`): only as the type of a stack slot (`alloc`) or a global.
- **tuple** (`(ctrl, mem, i32)`): see [tuples](#tuples-and-projections).
- **control** (`ctrl`).
- **memory** (`mem`).

## Opcodes

[`ir/opcodes.inc`](../../src/backend/ir/opcodes.inc) is the full list, with the inputs of each opcode. Each item below gives a group, its opcodes and their inputs.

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

## Rules

The [verify](../passes/README.md#verify) pass checks the graph. These are the main rules. [`pass/verify.cpp`](../../src/backend/pass/verify.cpp) has all of them.

- Each input of a node lists the node as a user, and each user lists the node as an input.
- No input is null or a node of another function.
- Each opcode has the right number of inputs, with control, memory and data in the right places.
- Types match: a binary node and its first operand, the return value and the return type of the function, a `proj` and its tuple element.
- A `phi` has one value per input of its `region`.
- There is exactly one `start` and one `stop`. `stop` collects exactly the `return` nodes of the function, and there is at least one `return`.
- A float `select` must be an `f32` or `f64` min or max. Its condition is an `flt` or `fgt` of its two values.
