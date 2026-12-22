# llvm-test-suite tests (imported)

- Upstream: https://github.com/llvm/llvm-test-suite, `SingleSource/UnitTests` and `SingleSource/Regression/C` at commit `d4ab52105d7400f270c29fc223713c8662a692b0`.
- License: Apache-2.0 WITH LLVM-exception, older parts also under the UIUC/NCSA license, see `license`. `testcase-CGExprConstant.c` and `testcase-ExprConstant-2.c` are fuzzed from c-testsuite, `Regression/C/badidx.c` comes from the Bagley shootout.
- Changed: a directive block at the top of each case.
- Expected values: the upstream `.reference_output` files. `SetjmpLongjmp/C` has none, gcc and clang agree on its values. Four `testcase-*` cases print no final newline, so only their exit code is checked.
- Left out: other languages and targets, extensions, headers rat lacks, UB the sanitizers find, implementation-defined results, programs that are not C99 or need arguments.
