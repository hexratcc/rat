## The rat tool

`make` builds `bin/rat`. It reads a module in the [text format](IR.md#text-format), runs passes and prints the result.

```bash
bin/rat -passes fold,gvn file.rat              # run two passes, print text
bin/rat -passes simplifycfg -emit dot file.rat | dot -Tsvg > file.svg
bin/rat -list-passes
```

- `-passes a,b,...`: passes to run, in order.
- `-emit text|dot`: print text with the [text emitter](PASSES.md#tool-passes) (default) or a [Graphviz graph](PASSES.md#tool-passes).
- `-o file`: write to `file` instead of stdout.
- `-verify`: run [verify](PASSES.md#tool-passes) after the passes. Errors go to stderr. The exit status stays 0.
- `-stats`: print whether each pass changed the IR, then the pass statistics, to stderr.
- `-list-passes`: list the IR passes.
- `-h`, `-help`: print the options.
- `-version`: print the version.

Options with a value also accept `-name=value`, for example `-passes=a,b`. With no input file, `rat` reads stdin.
