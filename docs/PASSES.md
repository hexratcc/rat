## Passes

The C frontend builds a [graph](IR.md) for each function, and the IR passes change that graph until the machine passes turn it into x86-64 code.

### IR passes

- [**fold**](../src/backend/pass/opt/fold.h): constant folding and algebraic simplification as local graph rewrites
- [**simplifycfg**](../src/backend/pass/opt/simplify_cfg.h): folds constant branches, merges single-pred regions, turns cheap diamonds into `select`
- [**gvn**](../src/backend/pass/opt/gvn.h): global value numbering of pure values
- [**memoryopt**](../src/backend/pass/opt/memory_opt.h): store-to-load forwarding, redundant load elimination, loop-carried forwarding
- [**inline**](../src/backend/pass/opt/inline.h): inlines small non-recursive callees, turns `sqrt` and `fabs` calls into nodes
- [**strengthreduce**](../src/backend/pass/opt/strength_reduce.h): widens `i8` to `i32` loop counters to `i64`
- [**loadcanon**](../src/backend/pass/opt/load_canon.h): moves loads to the earliest memory state that holds their bytes, for slp
- [**slp**](../src/backend/pass/opt/slp.h): scheduling-free SLP vectorization of adjacent stores and reductions (SSE4.1)
- [**dfe**](../src/backend/pass/opt/dead_func_elim.h): removes unreferenced `static` functions

### Machine passes

- [**x86-lower**](../src/backend/pass/emit/x86/x86_lower.h): [global code motion](../src/backend/codegen/schedule.h), then instruction selection with address modes and the ABI
- [**regalloc**](../src/backend/codegen/reg_alloc.h): priority bin-packing register allocation, [local mode](BACKENDS.md#local-mode) at `-O0`
- [**x86-peephole**](../src/backend/pass/emit/x86/x86_peephole.h): removes redundant copies, reloads and dead spill stores
- [**x86-layout**](../src/backend/pass/emit/x86/x86_layout.h): fallthrough block order, test-block duplication, jump forwarding, loop alignment
- [**x86-encode**](../src/backend/pass/emit/x86/x86_encode.h): frame, encoding, DWARF debug info, ELF object emission

### Tool passes

These passes do not change the code. `x86-cfg-emitter` is a machine pass, the others are IR passes.

- [**verify**](../src/backend/pass/verify.h): edge consistency and IR invariant checks
- [**text-emitter**](../src/backend/pass/emit/text_emitter.h): IR dump in the [text format](IR.md#text-format)
- [**graph-emitter**](../src/backend/pass/emit/graph_emitter.h): IR dump as Graphviz
- [**x86-cfg-emitter**](../src/backend/pass/emit/x86/x86_cfg_emitter.h): machine CFG dump as Graphviz

### Pipeline

By default `ratcc` (`bin/cc`) doesn't optimize. At `-O0` only `x86-lower`, `regalloc` in [local mode](BACKENDS.md#local-mode) and `x86-encode` run, just enough for an object file. You can write `-O2`, `-O3` or `-Os`, but you get `-O1`, which starts with these IR passes:

```text
fold simplifycfg gvn memoryopt inline fold gvn simplifycfg memoryopt strengthreduce fold gvn loadcanon slp fold gvn dfe
```

Here's what they do to a small file:

```c
static int square(int x) { return x * x; }

int f(int x) { return square(x) + square(x) + square(3); }
```

The first four passes find nothing to do here. Then `inline` replaces the calls with three multiplications. Now `fold` can turn `3 * 3` into 9, and `gvn` sees that the other two are the same and keeps one. That's why both run again after `inline`. Nothing calls `square` anymore, and since it's `static`, `dfe` removes it. After that, all five [machine passes](#machine-passes) run in the order listed above.

You can pick the passes yourself or time them:

```bash
bin/cc -c -O1 -fpasses=fold,gvn file.c    # only these two IR passes
bin/cc -c -O1 -fverify file.c             # one more IR pass at the end
bin/cc -c -O1 -ftime-passes file.c        # print how long each pass took
```

The machine passes still come from the `-O` level. You can pick those with `-fmachine-passes=`, but without `x86-encode` you don't get an object file.

To see what a single IR pass does, run [`rat -passes`](RAT_TOOL.md) on an IR file.

### Writing a pass

#### Kinds of passes

Like most optimizations, `fold` only has to see one function at a time, so it's a `FunctionPass` with a `runOnFunction`. `dfe` has to see the whole module to find out what's unused, so it's a plain `Pass`.

For the [machine IR](BACKENDS.md#machine-ir) there's the [`MachinePass`](../src/backend/pass/pass.h). It also gets one function at a time, in `run`. But `x86-encode` can't write the object file before it has seen all of them, so there's also a `finish` that runs once at the end.

#### How passes run

In the file above, `square` goes first, because `f` calls it. It gets through all IR passes except `dfe` before `f` starts. If every pass went over both functions before the next one started, `inline` would copy a `square` that `strengthreduce` and `slp` haven't seen yet. A plain `Pass` like `dfe` waits until both are done.

`fold` is in the list four times, but it only runs once on `square`, because none of the passes change it. Each function has a version number that goes up when a node is added or removed or an input changes. `runOnFunction` returns the number of changes it made. When that's 0, the pass manager skips the pass for that function until the version goes up.

`inline` can't be skipped like that, because a callee can change while the version of its caller stays the same. If your pass also reads other functions, return `false` from `onlyReadsFunction()`, and it always runs.

Setters like `setFlag` and `setLabel` don't raise the version. If that's all your pass changes, call `fn.touch()`, otherwise a later pass can skip the function.

#### Example

Here's a small pass that replaces `x + 0` with `x`. You don't need it, because `fold` already does that, but it has all the parts of a real one. The header goes into `src/backend/pass/opt/add_zero.h`:

```cpp
// removes x + 0
#pragma once

#include "core.h"
#include "pass/pass.h"

#include <iosfwd>

namespace rat {
  struct AddZeroPass : FunctionPass {
    U32 runOnFunction(Function& fn, const TargetInfo& target) override;
    void printStats(const Module& module, std::ostream& os) const override;
  private:
    U32 removed = 0;
  };
} // namespace rat
```

The implementation goes into `src/backend/pass/opt/add_zero.cpp`:

```cpp
#include "pass/opt/add_zero.h"

#include "ir/function.h"
#include "ir/node.h"

#include <ostream>

namespace rat {
  U32 AddZeroPass::runOnFunction(Function& fn, const TargetInfo&) {
    U32 changed = 0;
    for(Node* n : fn) {
      if(n->getOpcode() != Opcode::Add || !n->hasUsers()) continue;
      ConstantNode* rhs = dyn_cast<ConstantNode>(n->getInput(1));
      if(!rhs || rhs->getValue() != 0) continue;
      n->replaceAllUsesWith(n->getInput(0));
      ++changed;
    }
    if(changed) fn.eliminateDeadNodes();
    removed += changed;
    return changed;
  }

  void AddZeroPass::printStats(const Module&, std::ostream& os) const {
    os << "addzero: removed " << removed << "\n";
  }
} // namespace rat
```

The second input might not be a constant, and then `dyn_cast` returns null. There's also a `cast` that doesn't check anything, so only use it when you know the opcode. After `replaceAllUsesWith` nothing uses the `add` anymore, but it stays in the graph until `eliminateDeadNodes` removes it. The loop skips an `add` without users, because that one was already dead and isn't a change.

Then add the pass to the table in [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp):

```cpp
#include "pass/opt/add_zero.h"
...
{"addzero", "remove x + 0", &mk<Pass, AddZeroPass>},
```

Run `make`, which finds the new file by itself, and try the pass on some [IR](IR.md#text-format). `verify` tells you if it broke the graph, and `-stats` shows how many `add`s it removed:

```bash
bin/rat -passes addzero,verify -stats file.rat
```

Every new optimization needs an [IR test](TESTING.md). To run yours in `ratcc -O1` too, add its name to `kDefaultOpt` below the table.

In your own C++ program, create passes with [`createPass`](API.md#running-passes) or `createMachinePass`. With `std::make_unique` the pass has no name and `PassManager::run` crashes.

If your pass prints while it runs, let its constructor take a `std::ostream&`. That's stderr in `ratcc` and the normal output in `rat`. In a machine pass it's the object file though, and after a single line of text rat's linker says `not an ELF file`. Print to `std::cerr` there.

#### Working with nodes

`addzero` only calls `eliminateDeadNodes` after its loop. `for(Node* n : fn)` walks over the vector that holds the nodes, and creating or removing one inside the loop can crash or skip nodes. If you have to create nodes, first collect the ones you want to change, like `strengthreduce`, and change them after the loop.

`fn.add` and the other [helpers](API.md#building-code) that only compute a value work in a pass, but `fn.load` doesn't. It adds the load to the block where the frontend stopped, which can be the wrong arm of an `if`. Stores, calls and everything else that belongs to a block have the same problem, so create those with [`fn.make(op, type, inputs)`](../src/backend/ir/function.h).

A new node has no source line, and the debugger shows its code under whatever line came before. When it replaces another node, copy the line with `n->setLoc(old->getLoc())`. The variables you see in the debugger move along with [`replaceAllUsesWith`](../src/backend/ir/node.h), but `setInput` can lose them.

This folds an `if` whose condition is always true:

```cpp
Node* thenArm = iff->projection(IfNode::thenProjIndex());
thenArm->replaceAllUsesWith(iff->getControlInput());
iff->setInput(0, nullptr);
```

`thenArm` is the [projection](IR.md#tuples-and-projections) of the arm that stays. The last line cuts off the `if`, but it doesn't delete anything. The `if` and its other arm stay in the graph until you call `fn.pruneUnreachable()`, so do that after your loop.

`getControlInput()` returns null for a `region`, because that can have more than one [control input](IR.md#edges).

#### Analyses

Before you move a load past a store, ask [`AliasAnalysis`](../src/backend/analysis/alias_analysis.h) if they can overlap. It knows that `a[i]` and `a[i + 1]` don't if `i` is an `int`. With an `unsigned` it only says `MayAlias`, because `i + 1` could wrap around. When the answer is `MustAlias`, both start at the same address, but their sizes can still differ.

The graph doesn't say which block an `add` goes into. To find out, build a [`Schedule`](../src/backend/codegen/schedule.h). If you only need the blocks themselves, the dominators or the loop depth, `Schedule sched(fn, false)` skips placing the nodes.

`inline` doesn't inline recursive functions. It finds them in the [call graph](../src/backend/analysis/call_graph.h), which your pass gets if you override `beginModule(module, graph)`. Calls through pointers aren't in there, so a function that calls itself through one doesn't look recursive.
