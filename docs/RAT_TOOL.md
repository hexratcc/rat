## The rat tool

`bin/rat` runs [passes](PASSES.md) on a module in the [text format](IR.md#text-format) and prints the result. It reads the module from a file or from stdin:

```bash
bin/rat -passes fold,gvn file.rat              # run two passes, print text
bin/rat -passes simplifycfg -emit dot file.rat | dot -Tsvg > file.svg
bin/rat -list-passes
```

`bin/rat -help` lists the other options.

The text output contains color codes, which `rat` and [`rat-test`](TESTING.md#ir-tests) ignore in their input.

By default, `rat` does not report invalid IR. With `-verify`, it checks the IR after the last pass and prints errors to stderr, but the exit code is still 0. To find the pass that produces invalid IR, add [`verify`](PASSES.md#tool-passes) between the passes, as in `-passes fold,verify,gvn`. The messages of `verify` are then printed to the output, above the IR, and must be deleted before `rat` can read the output again.
