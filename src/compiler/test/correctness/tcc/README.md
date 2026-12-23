# TinyCC tests2 (imported)

- Upstream: https://repo.or.cz/tinycc.git, `tests/tests2` at commit `3d75aa81765c1231b00a54249e3febb3619f0fb0`.
- License: copied from picoc (BSD-3-Clause, see `license`) or added by TinyCC (LGPL-2.1 or later, see `COPYING`). Test inputs only, nothing here is linked into the compiler.
- Changed: a directive block at the top of each case.
- Expected values: gcc 15 and clang 21 agree at `-O0` and `-O2`, and match the upstream `.expect` files except for trailing spaces and tcc-only output.
- Left out: cases that `../c-testsuite` has, tcc modes and flags, extensions, headers rat lacks, UB the sanitizers find, and programs gcc or clang reject.
