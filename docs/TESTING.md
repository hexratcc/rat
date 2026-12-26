## Testing

### IR tests

Each `.rat` file in [`src/backend/test`](../src/backend/test/) is one test. `fold_const.rat` checks that `fold` turns 2 + 3 into 5:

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

`bin/rat-test` runs the [passes](PASSES.md) on the first [module](IR.md#text-format) and checks that the second one comes out. The new constant `v8` sits below the `return` that uses it, because nodes are printed in the order they were created.

The ids and the spacing don't have to match, because `rat-test` parses the output and `@expect` and prints both again before it compares them. The order of the lines can matter though. Two swapped constants are enough to fail a test.

The output can match `@expect` and still not be valid IR. With `@passes fold verify` the test also fails if [`verify`](PASSES.md#tool-passes) prints something, even if it's only a [false alarm](IR.md#rules). Use a space there and not a comma, because `rat-test` reads `fold,verify` as one name.

You don't have to write the input for a new test by hand. The C compiler can print the IR of a C file, and then you run the pass on that:

```bash
bin/cc -c -ftext-emitter file.c -o /dev/null 2> input.rat   # the IR before any pass
bin/rat -passes fold input.rat                              # prints what goes below @expect
bin/rat-test src/backend/test/fold_new_case.rat
bin/rat-test -j8                                            # all tests, 8 at a time
```

The input needs its own file, because `bin/rat` can't read the `@` lines of a test. It can't read compiler warnings either, so delete them if there are any. Read the output before you paste it, because if `fold` got it wrong, the test expects the wrong result. Then save the test in `src/backend/test`, with a name that starts with the pass or the area, like `fold_` or `mem_`.

### C tests

The correctness suite in [`src/compiler/test/correctness`](../src/compiler/test/correctness/) compiles small C files with `ratcc` (`bin/cc`), links them and runs them. This one checks that `atexit` works:

```c
// expect: 0
// output:
//| main
//| handler
// glibc keeps atexit in libc_nonshared.a, not in libc.so.6
#include <stdio.h>
#include <stdlib.h>

static void handler(void) { puts("handler"); }

int main(void) {
	atexit(handler);
	puts("main");
	return 0;
}
```

Every case needs an `// expect:` with the value that `main` returns. Here that isn't enough, because `main` returns 0 even if `handler` never runs. So there's also an `// output:`, and the `//|` lines have to match all of stdout. Without an `// output:`, stdout isn't checked.

This case has no `// passes:` line, so it's built at `-O1`. To test only `fold` and `gvn`, add `// passes: fold,gvn`, and you get `-O0` with just those two IR passes. An empty list gives you plain `-O0`.

If `ratcc` puts an argument in the same wrong register in the caller and the callee, the case still passes. To catch that, the caller or the callee has to come from another compiler. With `// host-side:` the host compiler builds the file too, and both objects go into one program. In [`abi_zext_args.c`](../src/compiler/test/correctness/custom/abi_zext_args.c) the callees are in `#ifdef RAT_HOST_SIDE`, which only the host compiler sees, and the caller is in the `#else`.

Put a new case into the `custom` folder and the suite finds it. A few cases are left out, mostly because they need something rat doesn't have, like 128-bit integers. They're all in [`skip`](../src/compiler/test/correctness/skip), with the reason next to each one.

To run only one case, even one from `skip`, give its path from the root of the repository:

```bash
src/compiler/test/correctness/run.py src/compiler/test/correctness/custom/atexit_nonshared.c
```

### All tests

Most of the other C suites build a project like sqlite or zlib. Those are git submodules, which a normal clone leaves empty, so get them first:

```bash
git submodule update --init           # once, before the first run
make test                             # IR tests, assembler tests and all C suites
make test SUITES="correctness lz4"    # only these two, no IR or assembler tests
```

`SUITES` takes the names of the folders in [`src/compiler/test`](../src/compiler/test/).
