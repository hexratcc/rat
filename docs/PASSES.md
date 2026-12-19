## Passes

This page lists every pass by its name in [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp). [Writing a pass](#writing-a-pass) shows how to add one.

- **IR passes** change or read the [graph](IR.md). Use their names with `rat -passes`, `ratcc -fpasses=`, `@passes` in [IR tests](TESTING.md) and `createPass`.
- **Machine passes** turn the graph into machine code. They always run after all IR passes. Use their names with `ratcc -fmachine-passes=` and `createMachinePass`.

### IR passes

- [**fold**](../src/backend/pass/opt/fold.h): constant folding and algebraic simplification as local graph rewrites
- [**simplifycfg**](../src/backend/pass/opt/simplify_cfg.h): folds constant branches, merges single-pred regions, turns cheap diamonds into `select`
- [**gvn**](../src/backend/pass/opt/gvn.h): global value numbering of pure values
- [**memoryopt**](../src/backend/pass/opt/memory_opt.h): store-to-load forwarding, redundant load elimination, loop-carried forwarding
- [**inline**](../src/backend/pass/opt/inline.h): inlines small non-recursive callees, turns `sqrt` and `fabs` calls into nodes
- [**strengthreduce**](../src/backend/pass/opt/strength_reduce.h): widens counted `i32` induction variables to `i64`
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

`ratcc -O1` runs these IR passes in this order. `-O0` runs none.

```text
fold simplifycfg gvn memoryopt inline fold gvn simplifycfg memoryopt strengthreduce fold gvn loadcanon slp fold gvn dfe
```

All passes except `dfe` form one [group](#how-passes-run). A group runs on one function at a time, callees first. So `inline` copies a fully optimized callee.

Then the [machine passes](#machine-passes) run:

- `-O0`: `x86-lower`, `regalloc` in [local mode](BACKENDS.md#local-mode), `x86-encode`.
- `-O1`: `x86-lower`, `regalloc`, `x86-peephole`, `x86-layout`, `x86-encode`.

`-O2`, `-O3` and `-Os` are the same as `-O1`. Other `ratcc` options:

- `-fpasses=a,b`: run these IR passes instead.
- `-f<pass>`: add one IR pass at the end.
- `-fmachine-passes=a,b`: run these machine passes instead.
- `-fpass-stats`: print pass statistics.
- `-ftime-passes`: print the time of each pass.

### Writing a pass

#### Kinds of passes

[`pass/pass.h`](../src/backend/pass/pass.h) has three base types.

- `FunctionPass`: runs on one function at a time. Override `runOnFunction(fn, target)`. Return the number of changes, 0 for none.
- `Pass`: runs on the whole module, once. Override `run(module, target)`. Return true if something changed.
- `MachinePass`: runs on the machine code of one function, after all IR passes. Override `run(module, fn, mf, target)`, and optionally `finish(module, target)` after the last function.

Most optimizations are a `FunctionPass`. Use `Pass` when the pass changes more than one function, like `dfe`.

#### How passes run

`PassManager` runs the passes in the order you add them.

- **Consecutive function passes form a group.** For each function, all passes of the group run before the next function starts. Functions come in [call graph](#analyses) order, callees first. The pass manager makes the call graph once, at the start of the group. Override `beginModule(module, graph)` to read it before the first function.
- **A module pass** runs once. It splits the function passes before and after it into two groups.
- **Machine passes** run after all IR passes, function by function in module order. Then `finish` runs once for each machine pass.

**Skipping clean functions.** Each function has a version. Every new node and every input change increments it. When `runOnFunction` returns 0, the pass manager marks the function clean for that [pass name](#passes). The next run of a pass with the same name skips the function if its version did not change.

- If your pass reads other functions, not only the one it changes, override `onlyReadsFunction()` to return `false`. The pass manager then never skips it. `inline` does this.
- `setFlag`, `setLabel` and the other setters do not change the version. If a setter is the only change, call `fn.touch()`.

#### Example

This pass replaces `x + 0` with `x`.

`src/backend/pass/opt/add_zero.h`:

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

`src/backend/pass/opt/add_zero.cpp`:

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

[Working with nodes](#working-with-nodes) explains the node calls.

Then add the pass to the table in [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp):

```cpp
#include "pass/opt/add_zero.h"
...
{"addzero", "remove x + 0", &mk<Pass, AddZeroPass>},
```

The Makefile finds the new `.cpp` file by itself. `bin/rat -passes addzero` runs the pass. Add `-stats` to print its statistics. To run it in `ratcc -O1`, add its name to `kDefaultOpt` in `pass_registry.cpp`.

Always make passes with [`createPass`](API.md#running-passes) or `createMachinePass`. They set the pass name. A pass made with `std::make_unique` has no name. It runs, but then `PassManager::run` crashes.

If the pass has a constructor that takes `std::ostream&`, `createPass` gives it the caller's stream. `rat` gives its output stream to the passes of `-passes`. `ratcc` gives stderr to all IR passes.

Add an [IR test](TESTING.md) for each new rewrite.

#### Working with nodes

[`ir/node.h`](../src/backend/ir/node.h) has the node API.

- `getOpcode()`, `getType()`, `getInput(i)`, `getInputCount()` and `getUsers()` read a node.
- `isCFG()`, `hasSideEffects()` and `isCommutative()` come from [`ir/opcodes.inc`](../src/backend/ir/opcodes.inc). `getControlInput()` gives the [control input](IR.md#edges), and `projection(i)` finds a [projection](IR.md#tuples-and-projections).
- `setInput(i, n)`, `addInput(n)` and `removeInput(i)` change inputs. The user lists stay correct.
- `replaceAllUsesWith(n)` makes every user of the node use `n` instead. The old node usually becomes dead.
- `fn.eliminateDeadNodes()` removes unused nodes without side effects. Pass `true` to also remove unused control nodes. `fn.pruneUnreachable()` removes loads, stores, calls and phis that have no control input, and all nodes that use them.
- `fn.make(op, type, inputs)` makes a new node. The [value helpers](API.md#building-code) like `fn.add` and `fn.constInt` work in a pass too, but the block, variable and memory helpers do not.
- `isa<T>(n)`, `dyn_cast<T>(n)` and `cast<T>(n)` give typed views like `LoadNode` or `PhiNode`, with named getters for the inputs.

**Debug info.** A new node has no source location. When a node replaces another one, copy the location with `n->setLoc(old->getLoc())`. `replaceAllUsesWith` moves the debug variables of the old node to the new one. `setInput` does not. See [`ir/debug_info.h`](../src/backend/ir/debug_info.h).

#### Analyses

- [`analysis/call_graph.h`](../src/backend/analysis/call_graph.h): direct calls, callees-first order, `isCyclic`.
- [`analysis/alias_analysis.h`](../src/backend/analysis/alias_analysis.h): `NoAlias`, `MayAlias` or `MustAlias` for two memory accesses.
- [`analysis/address.h`](../src/backend/analysis/address.h): an address as a base, scaled terms and a constant offset.
- [`codegen/schedule.h`](../src/backend/codegen/schedule.h): blocks, dominators and loop depth.
