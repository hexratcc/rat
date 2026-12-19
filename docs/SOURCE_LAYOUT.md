## Source layout

The rat backend takes a [Sea of Nodes](https://en.wikipedia.org/wiki/Sea_of_nodes) IR, optimizes it and writes x86-64 ELF object files. The C frontend `ratcc` ([`src/compiler`](../src/compiler/), built as `bin/cc`) uses it. The backend does not depend on C.

- [`src/backend/ir`](../src/backend/ir/): nodes, types, functions, modules, text parser.
- [`src/backend/pass`](../src/backend/pass/): pass manager and registry.
- [`src/backend/pass/opt`](../src/backend/pass/opt/): optimization passes.
- [`src/backend/pass/emit`](../src/backend/pass/emit/): text and graph printers, x86 machine passes.
- [`src/backend/analysis`](../src/backend/analysis/): call graph, address and alias analysis.
- [`src/backend/codegen`](../src/backend/codegen/): scheduler, machine IR, register allocator.
- [`src/backend/target`](../src/backend/target/): target info, x86 ABI, object files, DWARF.
- [`src/backend/test`](../src/backend/test/): IR tests.
- [`src/asm`](../src/asm/): x86 assembler that the [encoder](PASSES.md#machine-passes) uses.
