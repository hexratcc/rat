## Testing

### IR tests

An IR test is a `.rat` file in [`src/backend/test`](../src/backend/test/). `bin/rat-test` runs the [passes](PASSES.md) in `@passes` on the [module](IR.md#text-format) in `@input` and compares the output with `@expect`. For example, `fold_const.rat` checks that `fold` replaces 2 + 3 with 5:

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

Nodes are printed in the order in which they were created, so the new constant `v8` is below the `return` that uses it.

Before the comparison, the output and `@expect` are parsed and printed again. This removes differences in spacing. Differences in node ids are also removed if the module has only one function. The order of the lines can matter. For example, a test fails if two constants are swapped.

`rat-test` does not check that the output is valid IR. With `@passes fold verify`, the test also fails if [`verify`](PASSES.md#tool-passes) prints a message, including a [false positive](IR.md#rules). Separate the names with spaces, because `fold,verify` is read as one name.

The input and the expected output of a new test can be generated from a C file:

```bash
bin/cc -c -ftext-emitter file.c -o /dev/null 2> input.rat   # the IR before any pass
bin/rat -passes fold input.rat                              # prints what goes below @expect
bin/rat-test src/backend/test/fold_new_case.rat
bin/rat-test -j8                                            # all tests, 8 at a time
```

The input must be in its own file, because `bin/rat` cannot read the `@` lines of a test. Delete any compiler warnings from this file, and check that the output is correct before pasting it below `@expect`. Save the test in `src/backend/test` with a name that starts with the pass or the area, such as `fold_` or `mem_`.

### C tests

The correctness suite in [`src/compiler/test/correctness`](../src/compiler/test/correctness/) compiles small C files with `ratcc` (`bin/cc`), links them and runs them. The following case tests `atexit`:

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

Each case must contain an `// expect:` line with the return value of `main`. If it also contains an `// output:` line, the `//|` lines after it must match all of stdout, which is otherwise not checked.

By default, a case is compiled at `-O1`. With `// passes: fold,gvn`, it is compiled at `-O0` with only these two IR passes. An empty list selects plain `-O0`.

If `ratcc` compiles both the caller and the callee, a case can pass even if both use the same wrong register for an argument. With `// host-side:`, the host compiler also compiles the file, and both objects are linked into one program. The caller or the callee must then be compiled only by the host compiler. In [`abi_zext_args.c`](../src/compiler/test/correctness/custom/abi_zext_args.c), the callees are in `#ifdef RAT_HOST_SIDE`, which is only defined for the host compiler, and the caller is in the `#else`.

Add new cases to the `custom` folder, where they are found automatically. A few cases are not run, mostly because they need a feature that rat does not support, such as 128-bit integers. They are listed in [`skip`](../src/compiler/test/correctness/skip) with the reason.

To run a single case, including one from `skip`, pass its path from the repository root:

```bash
src/compiler/test/correctness/run.py src/compiler/test/correctness/custom/atexit_nonshared.c
```

### All tests

Most of the other C suites build a project such as sqlite or zlib. These projects are git submodules, so fetch them first:

```bash
git submodule update --init           # once, before the first run
make test                             # IR tests, assembler tests and all C suites
make test SUITES="correctness lz4"    # only these two, no IR or assembler tests
```

`SUITES` takes the names of the folders in [`src/compiler/test`](../src/compiler/test/).
