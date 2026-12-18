## Passes

This page lists every pass by its name in [`pass/pass_registry.cpp`](../src/backend/pass/pass_registry.cpp). [Writing a pass](#writing-a-pass) shows how to add one.

- **IR passes** change or read the [graph](IR.md). Use their names with `rat -passes`, `ratcc -fpasses=`, `@passes` in [IR tests](TESTING.md) and `createPass`.
- **Machine passes** turn the graph into machine code. They always run after all IR passes. Use their names with `ratcc -fmachine-passes=` and `createMachinePass`.

### Pipeline

`ratcc -O1` runs these IR passes in this order. `-O0` runs none.

```text
fold simplifycfg gvn memoryopt inline fold gvn simplifycfg memoryopt strengthreduce fold gvn loadcanon slp fold gvn dfe
```

All passes except `dfe` form one [group](#how-passes-run). A group runs on one function at a time, callees first. So [inline](#inline) copies a fully optimized callee.

Then the machine passes run:

- `-O0`: [x86-lower](#x86-lower), [regalloc](#regalloc) in [local mode](BACKENDS.md#local-mode), [x86-encode](#x86-encode).
- `-O1`: [x86-lower](#x86-lower), [regalloc](#regalloc), [x86-peephole](#x86-peephole), [x86-layout](#x86-layout), [x86-encode](#x86-encode).

`-O2`, `-O3` and `-Os` are the same as `-O1`. Other `ratcc` options:

- `-fpasses=a,b`: run these IR passes instead.
- `-f<pass>`: add one IR pass at the end.
- `-fmachine-passes=a,b`: run these machine passes instead.
- `-fpass-stats`: print pass statistics.
- `-ftime-passes`: print the time of each pass.

### Optimization

#### fold

[`opt/fold.h`](../src/backend/pass/opt/fold.h). Local rewrites of integer and pointer arithmetic, repeated until nothing changes.

- Operations on constants are computed, so `2 + 3` becomes `5`. Ones that can trap, like a division by zero, stay.
- Identities like `x + 0`, `x * 1`, `x - x`, `x & x` and `x ^ x` become their result.
- Constant chains: `(x + 1) + 2` becomes `x + 3`, and `(x * 3) * 2` becomes `x * 6`.
- By a power of two, a multiply becomes a shift, a division becomes shifts and an unsigned remainder becomes a mask. 32-bit division and remainder by other constants become a multiply.
- Compares and selects with a known result become a constant or one arm.
- `(x << c) | (x >> (w - c))` becomes one rotate, for 32 and 64 bits.

fold does not change float arithmetic. It can make duplicate nodes, so run [gvn](#gvn) after it.

<div align="center">
<img src="img/fold.svg" width="330" align="top"> <img src="img/fold-fold.svg" width="321" align="top">
<br><sub><code>fold.rat</code> before and after fold</sub>
</div>

#### gvn

[`opt/gvn.h`](../src/backend/pass/opt/gvn.h). Global value numbering. Two [pure](IR.md#edges) nodes with the same opcode, type and inputs become one. Input order does not matter for `add`, `mul` and other commutative opcodes.

It does not merge loads, nodes with more than two inputs such as `select`, or a division that can trap. [memoryopt](#memoryopt) merges loads.

<div align="center">
<img src="img/gvn.svg" width="288" align="top"> <img src="img/gvn-gvn.svg" width="288" align="top">
<br><sub><code>gvn.rat</code> before and after gvn</sub>
</div>

#### simplifycfg

[`opt/simplify_cfg.h`](../src/backend/pass/opt/simplify_cfg.h). Control flow cleanup, repeated until nothing changes.

- An `if` with a constant condition goes away, and control goes straight to the taken arm. An `if` where only one arm is used also goes away.
- Code that cannot be reached is removed.
- A [`region`](IR.md#branches) with one input is removed. Each of its phis is replaced by its one value.
- A small [diamond](IR.md#branches) becomes a `select`. Both arms must be empty, and each phi value must be cheap and safe to compute on both paths, so a division that can trap blocks it. A float value becomes a `select` only when the diamond computes a min or max.

<div align="center">
<img src="img/max.svg" width="299" align="top"> <img src="img/max-simplifycfg.svg" width="288" align="top">
<br><sub><code>max.rat</code> before and after simplifycfg</sub>
</div>

#### memoryopt

[`opt/memory_opt.h`](../src/backend/pass/opt/memory_opt.h). Removes loads that read a known value. It follows the [memory edges](IR.md#memory) back from a load and skips stores that cannot touch the same bytes. Two different stack slots or globals never overlap. Two pointer arguments can overlap, even with `restrict`. The search stops after 512 stores. Volatile loads stay.

- **Store to load forwarding.** If the search reaches a store of the same address, size and type, the load becomes the stored value.
- **Load CSE.** Two loads of the same address and memory state become one.
- **Loops.** A load in a loop that reads the value stored before the loop or the one stored in the previous iteration becomes a phi of the two. A load of a global or stack slot that the loop does not write now reads the memory state from before the loop, so the [scheduler](BACKENDS.md#schedule) can move it out of the loop.

<div align="center">
<img src="img/forward.svg" width="381" align="top"> <img src="img/forward-memoryopt.svg" width="381" align="top">
<br><sub><code>forward.rat</code> before and after memoryopt</sub>
</div>

#### inline

[`opt/inline.h`](../src/backend/pass/opt/inline.h). Copies the body of a called function into the caller. A call is inlined when:

- the callee is defined in the module and is not `noinline`,
- the callee has at most 96 nodes, has a `return`, and is not part of a call cycle,
- the argument and return types match the callee exactly.

A caller gets at most 256 inlined calls. Inlining stops when the caller has grown by more than 768 nodes. A call of `sqrt`, `sqrtf`, `fabs` or `fabsf` that the module does not define becomes an `fsqrt` or `fabs` node.

#### strengthreduce

[`opt/strength_reduce.h`](../src/backend/pass/opt/strength_reduce.h). Changes an `i32` loop counter to `i64`, so the `sext` before each address calculation goes away. It works only for a simple counted loop:

- a constant start and a constant positive step,
- a test `i < C` or `i <= C` with a constant `C`,
- no other branch and no call in the loop body,
- the counter is used only by the test and by `sext` to `i64`, directly or through `i + k`.

Multiply by a power of two is in [fold](#fold), not here.

#### loadcanon

[`opt/load_canon.h`](../src/backend/pass/opt/load_canon.h). Prepares stores for [slp](#slp). slp needs stores that follow each other on the [memory chain](IR.md#memory), and merges two stores only when no load reads the state between them. loadcanon changes such a load to read the earliest state on the chain that already holds its bytes. Run it just before slp. slp puts back the loads it did not use, but only if no other pass changed the function after loadcanon.

#### slp

[`opt/slp.h`](../src/backend/pass/opt/slp.h). Superword-level parallelism. Vectorizes straight-line code, not loops.

- **Stores.** Stores to adjacent addresses from one base pointer become one vector store. The stored values become vector operations.
- **Reductions.** An integer chain like `a + b + c + d` becomes vector operations and one final [`extract`](IR.md#opcodes). The chain can be `add`, `and`, `or` or `xor` on `i32` or `i64`, or min, max or `mul` on `i32`. For floats, only the last step packs. It can be `fadd`, `fmul`, min or max. Its two inputs must be the same operation, and they become one 2-lane vector operation.

Vectors are at most 16 bytes. The x86 code uses SSE4.1, see [x86-64](BACKENDS.md#values-and-registers). A store group must save at least two scalar operations, and a reduction at least one. `rat -passes slp -stats` prints the number of store groups (`windows`) and reductions.

#### dfe

[`opt/dead_func_elim.h`](../src/backend/pass/opt/dead_func_elim.h). Removes `static` (internal) functions that nothing calls and nothing takes the address of. A static function that only calls itself stays, because its own call counts as a use. The text format has no linkage, so dfe does nothing in `rat`.

### Tools

These passes do not change the graph.

#### verify

[`verify.h`](../src/backend/pass/verify.h). Checks the [rules](IR.md#rules) of the graph. Writes one line per problem to its output stream, like `max: v6: binary operands have different types`. It does not stop the pipeline. For its use in `rat` and in tests, see [the rat tool](RAT_TOOL.md) and [IR tests](TESTING.md#ir-tests).

#### text-emitter

[`emit/text_emitter.h`](../src/backend/pass/emit/text_emitter.h). Prints the module in the [text format](IR.md#text-format). Node ids are always in color, also in files. The parser ignores the colors.

#### graph-emitter

[`emit/graph_emitter.h`](../src/backend/pass/emit/graph_emitter.h). Prints the module as a Graphviz graph, like the figures in these docs. [Edges](IR.md#edges) lists the edge colors. `rat -emit dot` uses this pass. See [the rat tool](RAT_TOOL.md).

### Machine passes

All except `regalloc` are x86-64 passes. `regalloc` works for any target. See [x86-64](BACKENDS.md#x86-64).

#### x86-lower

[`emit/x86/x86_lower.h`](../src/backend/pass/emit/x86/x86_lower.h). [Schedules](BACKENDS.md#schedule) each function into blocks, then selects x86 instructions over virtual registers. It places stack slots and handles the calling convention.

#### regalloc

[`codegen/reg_alloc.h`](../src/backend/codegen/reg_alloc.h). Gives each virtual register a physical register or a stack slot. See [register allocation](BACKENDS.md#register-allocation).

#### x86-peephole

[`emit/x86/x86_peephole.h`](../src/backend/pass/emit/x86/x86_peephole.h). Runs after register allocation. Removes copies that do nothing and spill stores that nothing reads. A reload of a value that is still in a register becomes a register copy, or goes away if the target register already holds it.

#### x86-layout

[`emit/x86/x86_layout.h`](../src/backend/pass/emit/x86/x86_layout.h). Puts the blocks in an order where most branches fall through. Copies small compare-and-branch blocks into the blocks that jump to them. A jump to a block that only jumps goes straight to that block's target. Aligns the start of each loop.

#### x86-encode

[`emit/x86/x86_encode.h`](../src/backend/pass/emit/x86/x86_encode.h). Writes the prologue and epilogue, encodes the instructions and writes the ELF object file to its stream, with DWARF debug info if the module has it.

#### x86-cfg-emitter

[`emit/x86/x86_cfg_emitter.h`](../src/backend/pass/emit/x86/x86_cfg_emitter.h). Prints the machine blocks and instructions as a Graphviz graph. It is not in the default pipeline. See [looking at the machine code](BACKENDS.md#looking-at-the-machine-code).

### Writing a pass

#### Kinds of passes

[`pass/pass.h`](../src/backend/pass/pass.h) has three base types.

- `FunctionPass`: runs on one function at a time. Override `runOnFunction(fn, target)`. Return the number of changes, 0 for none.
- `Pass`: runs on the whole module, once. Override `run(module, target)`. Return true if something changed.
- `MachinePass`: runs on the machine code of one function, after all IR passes. Override `run(module, fn, mf, target)`, and optionally `finish(module, target)` after the last function.

Most optimizations are a `FunctionPass`. Use `Pass` when the pass changes more than one function, like [dfe](#dfe).

#### How passes run

`PassManager` runs the passes in the order you add them.

- **Consecutive function passes form a group.** For each function, all passes of the group run before the next function starts. Functions come in [call graph](#analyses) order, callees first. The pass manager makes the call graph once, at the start of the group. Override `beginModule(module, graph)` to read it before the first function.
- **A module pass** runs once. It splits the function passes before and after it into two groups.
- **Machine passes** run after all IR passes, function by function in module order. Then `finish` runs once for each machine pass.

**Skipping clean functions.** Each function has a version. Every new node and every input change increments it. When `runOnFunction` returns 0, the pass manager marks the function clean for that [pass name](#passes). The next run of a pass with the same name skips the function if its version did not change.

- If your pass reads other functions, not only the one it changes, override `onlyReadsFunction()` to return `false`. The pass manager then never skips it. [inline](#inline) does this.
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
