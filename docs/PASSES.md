## Passes

The IR passes transform the [graph](IR.md) that the C frontend builds for each function, and the machine passes translate it to x86-64 code.

### IR passes

- [fold](../src/backend/pass/opt/fold.h): constant folding and algebraic simplification as local graph rewrites
- [simplifycfg](../src/backend/pass/opt/simplify_cfg.h): folds constant branches, merges single-pred regions, turns cheap diamonds into `select`
- [gvn](../src/backend/pass/opt/gvn.h): global value numbering of pure values
- [memoryopt](../src/backend/pass/opt/memory_opt.h): store-to-load forwarding, redundant load elimination, loop-carried forwarding
- [inline](../src/backend/pass/opt/inline.h): inlines small non-recursive callees, turns `sqrt` and `fabs` calls into nodes
- [sroa](../src/backend/pass/opt/sroa.h): splits non-escaping frame slots into SSA values, their loads read the stored values
- [strengthreduce](../src/backend/pass/opt/strength_reduce.h): widens `i8` to `i32` loop counters to `i64`
- [loadcanon](../src/backend/pass/opt/load_canon.h): moves loads to the earliest memory state that holds their bytes, for slp
- [slp](../src/backend/pass/opt/slp.h): scheduling-free SLP vectorization of adjacent stores and reductions (SSE4.1)
- [dfe](../src/backend/pass/opt/dead_func_elim.h): removes unreferenced `static` functions

### Machine passes

- [x86-lower](../src/backend/pass/emit/x86/x86_lower.h): [global code motion](../src/backend/codegen/schedule.h), then instruction selection with address modes and the ABI
- [regalloc](../src/backend/codegen/reg_alloc.h): priority bin-packing register allocation, [local mode](BACKENDS.md#local-mode) at `-O0`
- [x86-peephole](../src/backend/pass/emit/x86/x86_peephole.h): removes redundant copies, reloads and dead spill stores
- [x86-layout](../src/backend/pass/emit/x86/x86_layout.h): fallthrough block order, test-block duplication, jump forwarding, loop alignment
- [x86-encode](../src/backend/pass/emit/x86/x86_encode.h): frame, encoding, DWARF debug info, ELF object emission

### Tool passes

These passes do not change the code. `x86-cfg-emitter` is a machine pass, the others are IR passes.

- [verify](../src/backend/pass/verify.h): edge consistency and IR invariant checks
- [text-emitter](../src/backend/pass/emit/text_emitter.h): IR dump in the [text format](IR.md#text-format)
- [graph-emitter](../src/backend/pass/emit/graph_emitter.h): IR dump as Graphviz
- [x86-cfg-emitter](../src/backend/pass/emit/x86/x86_cfg_emitter.h): machine CFG dump as Graphviz

### Pipeline

By default, `ratcc` (`bin/cc`) compiles at `-O0` and only runs `x86-lower`, `regalloc` in [local mode](BACKENDS.md#local-mode) and `x86-encode`. `-O2`, `-O3` and `-Os` are equivalent to `-O1`, which runs the following IR passes:

```text
fold simplifycfg gvn memoryopt inline sroa fold gvn simplifycfg memoryopt strengthreduce fold gvn loadcanon slp fold gvn dfe
```

All five [machine passes](#machine-passes) then run in the order listed above. Consider the following file:

```c
static int square(int x) { return x * x; }

int f(int x) { return square(x) + square(x) + square(3); }
```

`inline` replaces the calls with three multiplications. The `fold` and `gvn` after it evaluate `3 * 3` and merge the other two. `dfe` removes `square`, which is `static` and no longer called.

The following options select or time the passes:

```bash
bin/cc -c -O1 -fpasses=fold,gvn file.c    # only these two IR passes
bin/cc -c -O1 -fverify file.c             # one more IR pass at the end
bin/cc -c -O1 -ftime-passes file.c        # print how long each pass took
```

`-fmachine-passes=` replaces the machine passes of the `-O` level, and must include `x86-encode` to produce an object file. To run individual IR passes on an IR file, use [`rat -passes`](RAT_TOOL.md).

### Writing a pass

#### Kinds of passes

A `FunctionPass` operates on one function at a time and implements `runOnFunction`. Most optimizations, such as `fold`, are function passes. A pass that needs the whole module, such as `dfe`, is a plain `Pass`.

A [`MachinePass`](../src/backend/pass/pass.h) operates on the [machine IR](BACKENDS.md#machine-ir) of one function at a time in `run`. `finish` is called once after the last function, and `x86-encode` uses it to write the object file.

#### How passes run

The pass manager runs consecutive function passes on one function before it continues with the next one. Callees are processed before their callers, so that `inline` copies fully optimized callees. A plain `Pass` runs after the preceding passes have finished for all functions.

Each function has a version number that is incremented when a node is added or removed or an input changes. `runOnFunction` returns the number of changes it made. If it returns 0, the pass manager skips the pass for this function until the version changes. In the pipeline above, `fold` is listed four times but only runs once on `square`.

A pass that also reads other functions, such as `inline`, must return `false` from `onlyReadsFunction()`, so that it is never skipped. Setters such as `setFlag` and `setLabel` do not increment the version, so a pass that makes no other changes must call `fn.touch()`.

#### Example

The following pass replaces `x + 0` with `x`, which `fold` also does. The header is `src/backend/pass/opt/add_zero.h`:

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

The implementation is `src/backend/pass/opt/add_zero.cpp`:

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

`dyn_cast` returns null if the second input is not a constant, while `cast` performs no check and must only be used if the opcode is known. After `replaceAllUsesWith`, the `add` has no users and is removed by `eliminateDeadNodes`. The loop skips an `add` without users, because it is already dead and does not count as a change.

Add the pass to the table in [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp):

```cpp
#include "pass/opt/add_zero.h"
...
{"addzero", "remove x + 0", &mk<Pass, AddZeroPass>},
```

Run `make`, which picks up new source files, and run the pass on some [IR](IR.md#text-format). `verify` checks the graph, and `-stats` prints the number of removed `add` nodes:

```bash
bin/rat -passes addzero,verify -stats file.rat
```

Every new optimization needs an [IR test](TESTING.md). To run the pass in `ratcc -O1`, add its name to `kDefaultOpt` below the table.

Programs that use the C++ API should create passes with [`createPass`](API.md#running-passes) or `createMachinePass`, which set the name of the pass. `PassManager::run` crashes on a pass without a name.

A pass that prints while it runs should take a `std::ostream&` in its constructor. This stream is stderr in `ratcc` and the normal output in `rat`. For a machine pass, it is the object file, so machine passes should print to `std::cerr` instead. Otherwise, the rat linker reports `not an ELF file`.

#### Working with nodes

`for(Node* n : fn)` iterates over the vector that holds the nodes. Do not create or remove nodes inside the loop, because this can crash or skip nodes. Passes that create nodes should first collect the affected nodes and change them after the loop, as `strengthreduce` does.

A pass can use the [builder functions](API.md#building-code) that only compute a value, such as `fn.add`. Functions such as `fn.load` add the node to the block that the frontend used last. To create loads, stores, calls and other nodes that belong to a block, use [`fn.make(op, type, inputs)`](../src/backend/ir/function.h) instead.

A new node has no source line. If it replaces another node, copy the line with `n->setLoc(old->getLoc())`. [`replaceAllUsesWith`](../src/backend/ir/node.h) also updates the variables in the debug info, which `setInput` can lose.

The following code folds an `if` whose condition is always true:

```cpp
Node* thenArm = iff->projection(IfNode::thenProjIndex());
thenArm->replaceAllUsesWith(iff->getControlInput());
iff->setInput(0, nullptr);
```

`thenArm` is the [projection](IR.md#tuples-and-projections) of the arm that is kept. The last line only disconnects the `if`. Call `fn.pruneUnreachable()` after the loop over the nodes to remove the `if` and its other arm. `getControlInput()` returns null for a `region`, which can have more than one [control input](IR.md#edges).

#### Analyses

The [`AliasAnalysis`](../src/backend/analysis/alias_analysis.h) class determines whether two memory accesses can overlap, which must be checked before a load is moved past a store. For example, `a[i]` and `a[i + 1]` do not overlap if `i` is an `int`. If `i` is `unsigned`, the result is `MayAlias`, because `i + 1` can wrap around. `MustAlias` means that both accesses start at the same address, but their sizes can differ.

The [`Schedule`](../src/backend/codegen/schedule.h) class assigns nodes to blocks. `Schedule sched(fn, false)` skips this and only computes the blocks, the dominators and the loop depth.

The [call graph](../src/backend/analysis/call_graph.h) contains the direct calls in the module. Function passes receive it in `beginModule(module, graph)`. `inline` uses it to exclude recursive functions, but recursion through a function pointer is not detected.
