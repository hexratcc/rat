# gcc.dg run tests (imported)

- Upstream: https://github.com/gcc-mirror/gcc, `gcc/testsuite/gcc.dg` at commit `37bd5e4560f6cd85580c419def26c0d73de1150f`. GPLv3 or later, see `COPYING`. Test inputs only, nothing here is linked into the compiler.
- Changed: a leading `// expect: 0` line. The `dg-` comments have no effect here.
- Kept: `dg-do run` tests without GNU extensions, flags that change semantics or extra files, that gcc and clang pass with `-std=c99 -pedantic-errors` at `-O0` and `-O2` and with the sanitizers.
- Left out by hand: implementation-defined results, copies of other cases, and `torture/pr54027.c` (signed overflow that the sanitizers miss).
- Added by hand: `torture/pr41555.c`, valid C99 that clang rejects without `-Wno-parentheses`.
