## The rat tool

`bin/rat` shows you what a [pass](PASSES.md) does to the IR. After `make` you can give it some passes and a module in the [text format](IR.md#text-format), from a file or stdin, and it prints what comes out:

```bash
bin/rat -passes fold,gvn file.rat              # run two passes, print text
bin/rat -passes simplifycfg -emit dot file.rat | dot -Tsvg > file.svg
bin/rat -list-passes
```

`bin/rat -help` prints the other options.

If you open a saved output in an editor, you'll see color codes. `rat` and [`rat-test`](TESTING.md#ir-tests) ignore them, so you don't have to remove them before you run `rat` on the file again or paste it into a test.

Normally `rat` doesn't tell you when a pass breaks the IR. With `-verify` it checks the IR after the last pass and prints any mistakes to stderr, but it still exits with 0. To find out which pass broke it, put [`verify`](PASSES.md#tool-passes) between the passes, as in `-passes fold,verify,gvn`. Those messages end up in the output, above the IR. If you save that to a file, delete them before you run `rat` on it again.
