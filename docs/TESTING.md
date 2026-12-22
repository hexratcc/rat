## Testing

### IR tests

Each `.rat` file in [`src/backend/test`](../src/backend/test/) is one test. It runs [IR passes](PASSES.md) on an [IR](IR.md) input and compares the result with the expected output.

```rs
@name fold: constant arithmetic folds away
@passes fold

@input
func foldc() -> i32 {
  v0 = start : (ctrl, mem)
  v1 = stop : ctrl v7
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v4 = const : i32  3
  v5 = const : i32  2
  v6 = add : i32 v5, v4
  v7 = return : ctrl v2, v3, v6
}

@expect
func foldc() -> i32 {
  v0 = start : (ctrl, mem)
  v1 = stop : ctrl v7
  v2 = proj : ctrl  #0 "ctrl" of v0
  v3 = proj : mem  #1 "mem" of v0
  v7 = return : ctrl v2, v3, v8
  v8 = const : i32  5
}
```

The directives are:

- `@name text`: a short description.
- `@passes a b`: the IR passes to run, separated by spaces, not commas. If empty, no pass runs and `@expect` must equal the input.
- `@input`: the module in the [text format](IR.md#text-format), up to the next directive.
- `@expect`: the expected module.

The test parses and prints the pass output and `@expect` again, then compares them line by line. Node ids and spaces can differ. Lines must come in the same order, but a line can come before the nodes it uses.

If a pass writes anything, the test fails with `pass diagnostics`. So [`verify`](PASSES.md#tool-passes) in `@passes` works as a check.

#### Running

```bash
bin/rat-test                                  # all tests, from the repository root
bin/rat-test -j8 src/backend/test/slp_*.rat   # some tests
```

`-jN` runs `N` tests in parallel. `-q` hides the failure list and the final summary. The exit code is 0 when all tests pass.

#### Adding a test

1. Write the `@input` function. To get one from C, run `bin/cc -c -fpasses= -ftext-emitter file.c -o /dev/null`. It prints the IR to stderr before any pass runs.
2. Save the `@input` module alone as `input.rat`. Run the passes on it: `bin/rat -passes fold input.rat`. Here commas separate the passes, as in `fold,gvn`.
3. Check the output by hand. If correct, paste it as `@expect`. The test ignores color codes.
4. Name the file `<area>_<what>.rat`. The areas in use are `asm`, `fold`, `gvn`, `cfg`, `mem`, `inline`, `slp`, `sr`, `verify`, `roundtrip` and `pipeline`.

### C tests

The C suites test the C compiler `ratcc` (`bin/cc`) end to end. The correctness suite ([`src/compiler/test/correctness`](../src/compiler/test/correctness/)) compiles, links and runs each case, then checks the value that `main` returns. Directives are comments in the case:

- `// expect: N`: required. The value that `main` returns.
- `// expect-linux: N`: overrides `expect` on Linux.
- `// passes: a,b`: build at `-O0` and run these IR passes. Empty means none. No directive means `-O1`.
- `// output:`: the expected stdout follows, on `//| ...` lines.
- `// skip-target: linux`: do not run on Linux. `skip-x86-target` is an alias.
- `// include-dir: dir`: an extra include directory, relative to the case.
- `// host-side:`: also build the file with the host compiler and link it in.

Run one case with `src/compiler/test/correctness/run.py src/compiler/test/correctness/custom/abi_int_args.c`. The C test scripts need `python3`.

The corpora are listed in `CORPUS` in `run.py`. [`correctness/LICENSE`](../src/compiler/test/correctness/LICENSE) names the source and license of each, and [`correctness/skip`](../src/compiler/test/correctness/skip) the cases that do not run.

### All tests

```bash
make test                      # IR tests, assembler tests and all C test suites
make test SUITES=correctness   # one suite only
```

`make test` runs [`src/compiler/test/run.py`](../src/compiler/test/run.py). With `SUITES`, it runs only the named suites.
