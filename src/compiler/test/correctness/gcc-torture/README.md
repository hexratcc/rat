# GCC torture tests (imported)

- Upstream: https://github.com/gcc-mirror/gcc, `gcc/testsuite/gcc.c-torture/execute` at commit `37bd5e4560f6cd85580c419def26c0d73de1150f`, plus an older import whose commit is not recorded. GPLv3 or later, see `COPYING`. Test inputs only, nothing here is linked into the compiler.
- Changed: a leading `// expect: 0` line. `loop-2f.c` and `loop-2g.c` also have `// skip-target: windows`, and `20190901-1.c` lost its `dg-add-options` line.
- Kept: cases that gcc and clang pass at `-O0` and `-O2` and with the sanitizers. `pr128872.c` is the exception, gcc 15.3 aborts on it at `-O2`.
- Left out: extensions that clang or rat does not support, UB, other testsuite headers, and `execute/builtins`, which needs more than one file per test.
