## ir passes
- [**sccp**](./opt/sccp.h): sparse conditional constant propagation, finds constants and executable edges together
- [**fold**](./opt/fold.h): constant folding and algebraic simplification as local graph rewrites
- [**simplifycfg**](./opt/simplify_cfg.h): folds constant branches, merges single-pred regions, turns cheap diamonds into `select`
- [**gvn**](./opt/gvn.h): global value numbering of pure values
- [**memoryopt**](./opt/memory_opt.h): store-to-load forwarding, redundant load elimination, loop-carried forwarding
- [**inline**](./opt/inline.h): inlines small non-recursive callees, turns `sqrt` and `fabs` calls into nodes
- [**strengthreduce**](./opt/strength_reduce.h): replaces induction variable multiplies with new induction variables, widens i32 ones to i64
- [**loadcanon**](./opt/load_canon.h): moves loads to the earliest memory state that holds their bytes, for slp
- [**slp**](./opt/slp.h): scheduling-free SLP vectorization of adjacent stores and reductions (SSE)
- [**dfe**](./opt/dead_func_elim.h): removes unreferenced `static` functions

## machine passes
- [**x86-lower**](./emit/x86/x86_lower.h): [global code motion](../codegen/schedule.h), then instruction selection with address modes and the ABI
- [**regalloc**](../codegen/reg_alloc.h): priority bin-packing register allocation, local mode at `-O0`
- [**x86-peephole**](./emit/x86/x86_peephole.h): removes redundant copies, reloads and dead spill stores
- [**x86-layout**](./emit/x86/x86_layout.h): fallthrough block order, jump forwarding, loop alignment
- [**x86-encode**](./emit/x86/x86_encode.h): frame, encoding, DWARF variable locations, ELF or COFF object emission

## tool passes
- [**verify**](./verify.h): edge consistency and IR invariant checks
- [**text-emitter**](./emit/text_emitter.h): IR dump in the [text format](../README.md#text-format)
- [**graph-emitter**](./emit/graph_emitter.h): IR dump as Graphviz
- [**x86-cfg-emitter**](./emit/x86/x86_cfg_emitter.h): machine CFG dump as Graphviz
