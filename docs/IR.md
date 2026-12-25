## IR

Most compilers keep a function as blocks with a list of instructions in each. rat keeps it as one graph, which the C frontend builds and the [passes](PASSES.md) change. The nodes are the operations and the edges say what each of them needs, but there's no fixed order until the [backend](BACKENDS.md) turns the graph into machine code. That's called a [Sea of Nodes](https://en.wikipedia.org/wiki/Sea_of_nodes).

### A first function

Here's what `return a + b;` looks like in the [text format](#text-format):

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

Each line is a node. `v6` is an `add` of type `i32`, and its inputs `v4` and `v5` are the two arguments. They come out of `start`, together with control and the memory at entry, and each `proj` picks one of these four. The `return` takes the sum, but it also needs `v2` and `v3`. `v2` says when it runs, and `v3` is the memory that the caller sees. A function can have several `return` nodes, and `stop` collects them.

The arrows in the figure go from a node to its users. Every node keeps a list of them, which is how a pass that replaces `v6` finds the `return` it has to change.

### Edges

The black arrows in the figure are data. The red ones are control (`ctrl`), the path of execution from `start` through the branches and loops to a `return`. The blue ones (`mem`) stand for everything that's in memory at one point in the program. Every `store` or `call` takes one of these states and makes a new one. That keeps them in order, even if they write to different variables.

The `add` has no control input. It only computes a value, so the [scheduler](BACKENDS.md#schedule) can put it anywhere between its inputs and its users. That's how a `mul` gets out of a loop if its operands come from outside. There's no separate pass for it. Nodes that only compute a value are called pure.

A `store`, a `call` or a `return` stays in the block of its control input. A `load` can move up from there, for example out of a loop, and an integer division has no control input at all. But if the `*p` behind an `if(p)` moved above the `if`, the program would crash on a null pointer, and a division crashes when the divisor is 0. So the scheduler only moves these two above a branch if it knows that it's [safe](BACKENDS.md#schedule).

### Tuples and projections

`start` returns everything at once, as the tuple `(ctrl, mem, i32, i32)`, and a `proj` takes one part out by its number. Control and memory come first, so the arguments start at `#2`.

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

Both loads read from `v3`, which is memory as the caller left it. Loads don't make a new state, so these two can run in either order. The stores have to stay in order, because `v9` starts from the state that `v8` made.

If `v6` ran after `v8`, it would read the new value, and both integers would end up the same. No edge keeps `v6` in front of `v8`, so the scheduler has to put a load before the next store or call in its block that may write to the same address.

You get an address from an `alloc` (a stack slot) or a `global` (a global variable or a function). Pointer math is an `add` or `sub` with the `ptr` first and an offset in bytes second, so `p + 1` on an `int*` adds 4. Make the offset an `i64`. The [`verify`](#rules) pass accepts an `i32` too, but the x86-64 backend uses the whole register. The upper half of an `i32` [can be anything](BACKENDS.md#values-and-registers), and then the address is wrong.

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

The `if` splits control into "then" (`v8`) and "else" (`v9`), and `v6`, a signed less than, decides which one it takes. The two paths meet again at the `region`, which has one input for each.

`max` has to return `v5` if control came from `v8`, and `v4` if it came from `v9`. That's what the `phi` is for. Its first input is the `region`, and after that it has one value for each path, in the same order. If the paths leave memory in different states, a `phi` of type `mem` merges them the same way.

Nothing happens on either path here, so [`simplifycfg`](PASSES.md#ir-passes) turns everything from the `if` to the `phi` into `select : i32 v6, v5, v4`, which is `v6 ? v5 : v4` without a branch. On x86-64 that's a `cmovl`.

A `switch` takes an `i64` instead of a condition, and control goes to the `proj` with that number, counted from 0. If there are six of them and the number is 6, the program jumps to a random address. Nothing checks that, not even `verify`, so the C frontend puts an `if` with a range check in front. You need [one too](API.md#blocks) if you build a `switch` yourself.

### Loops

`sum` adds up the numbers from `0` to `n - 1`:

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

A loop is a `region` that control comes back to, here `v7` with the `loop` flag. Control gets there from `v2` the first time, and after that from `v12`. That's the back edge, the red arrow that goes up in the figure. A `continue` in a `while` loop adds another one.

The counter `v8` and the sum `v9` change in the loop, so both are phis of that `region`. The counter starts as `v5`, which is 0, and after each iteration it's `v14`, the old value plus 1. The two additions have no control input. They still run in the loop, because they use the phis, which have a new value in every iteration.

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

`f` may write to memory, so the `return` has to take the new state, `v7`, and not `v3`. The arguments of the `call` come last, here only `v4`. If you call a function pointer, it goes right in front of them.

The call is `fixed` because `f` isn't variadic. If you don't know that about a function, leave `fixed` out. Then the backend also sets [`al`](BACKENDS.md#calling-convention), which a variadic function like `printf` needs.

The C statement `asm("" ::: "memory")` becomes an `asm` node. It generates no code, but like the `call` it takes control and memory and makes new ones, so loads and stores can't move across it.

### Types

`int` and `unsigned` are both `i32`. The integers from `i1` to `i64` don't say if they're signed. Where that matters there are two opcodes, like `sdiv` and `udiv`. A `ptr` doesn't say what it points to either, so only the `load` or `store` knows the type of the value.

Structs have no type at all. The stack slot of a struct with four `int`s is just `[16 x i8]`, while an `int[4]` is still a `[4 x i32]`.

An `f128` is the `long double` from C, and on [x86-64](BACKENDS.md#values-and-registers) that's an 80-bit x87 number in 16 bytes.

### Rules

If you add an `i32` to an `i64`, the [`verify`](PASSES.md#tool-passes) pass prints `f: v6: binary operands have different types`. The compiler goes on with the broken graph though. The rules are in [`pass/verify.cpp`](../src/backend/pass/verify.cpp).

If you build a `select` between two floats, its condition has to be an `flt` or `fgt` of the same two `f32` or `f64` values, because the x86-64 backend only knows their minimum and maximum. With any other condition, even an `fle`, you can get a garbage value without an error, but `verify` warns you about it.

Some messages are false alarms, and the generated code is fine. If you subtract two pointers in C, `verify` prints `conversion requires integer source and destination`. An `extern` variable `e` gives you `Global references unknown symbol 'e'`, and at `-O1` a `return` behind an `if(0)` gives you `expects 2..3 inputs but has 0`. If you don't know whether a message comes from your own pass, run `verify` in front of it too.

### Text format

To see the IR of a C file, run the C compiler, `bin/cc`, with the [`text-emitter`](PASSES.md#tool-passes) pass, which prints it to stderr:

```bash
bin/cc -c -ftext-emitter file.c -o /dev/null
bin/cc -c -O1 -ftext-emitter file.c -o /dev/null   # after the passes
```

The [`rat`](RAT_TOOL.md) tool reads that text back, so you can try a pass on a function you wrote by hand. Here's a module with a global:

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

If you print a C program and read it back, it may not work anymore, because the text doesn't hold everything that's in a module. `int* p = &x;` is printed as `var p : ptr = ""` and comes back as a null pointer. A call through a function pointer is printed with an empty name (`""`) and comes back as a direct call. Aliases, alignment, debug info and the call ABI get lost too, and nothing is `static` anymore.

The parser remembers the ids of earlier functions. If a line uses a `v9` that the new function doesn't have yet, it can get the old one. That happens with some text printed at `-O1`, where new nodes end up below the lines that use them. `verify` finds the mix-up. When you write a module by hand, give every function its own ids.

A comment starts with `;` and needs its own line. On the same line as a `call`, a `v4` in the comment becomes another argument.

#### Globals

`counter` is 5 because its string is `"\05"`. Those are the bytes in memory, lowest first, and whatever you leave out is zero. `"`, `\` and everything that isn't printable ASCII are written in hex, like the `\05` here.

A C variable is always a `var`, even if you declare it `const`. A `const` in the IR is read-only, like a string literal.

#### Functions

`copy` is `noinline`, and its first parameter is `restrict`:

```rs
func copy(ptr restrict, ptr) -> void noinline {
```

`noinline` stops the [`inline`](PASSES.md#ir-passes) pass from copying the function into its callers. `restrict` means the same as in C.

#### Nodes

All opcodes are in [`ir/opcodes.inc`](../src/backend/ir/opcodes.inc). Some nodes carry something extra, like the name of the function in a `call`, and here are a few others. `v6` is a vector of four `i32`, which only the [`slp`](PASSES.md#ir-passes) pass makes:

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

`nsw` stands for no signed wrap. The C frontend sets it on a signed `add`, `sub` or `mul`, because signed overflow is undefined in C. The functions further up leave it out. With `nsw`, `slp` can tell that `a[i + 1]` comes right after `a[i]` when `i` is an `int`.

You can't really read a float constant. It's printed as its IEEE bits in decimal, so an `f32` 1.0 is 1065353216. An `f128` gets the bits of an `f64`.

The 291 in the `shuffle` is 0x0123, one hex digit per lane of the result, with lane 0 on the right. Lane 0 gets lane 3 of `v6`, lane 1 gets lane 2, and so on. The digits 4 to 7 would pick from the second input.

The parser doesn't notice if two nodes have the same id, and it skips a misspelled flag, so a `load` with `volatle` isn't volatile. If you leave out the `stop` line, it makes one that no `return` is connected to. `verify` finds the missing `stop`, but it won't tell you about the ids or the flag.

The nodes get new ids when they're read, so if `rat -verify` complains about `v6`, that's the `v6` in the output and not the one in your file.
