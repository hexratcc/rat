# lacc tests (imported)

- Upstream: https://github.com/larmel/lacc, `test/c89`, `test/c99` and `test/c11` at commit `30839843daaff9d87574b5854854c9ee4610cdcd`. MIT, see `license`.
- Changed: a directive block at the top of each case.
- Expected values: gcc 15 and clang 21 agree at `-O0` and `-O2` with `-std=c11`. Output that `//|` lines cannot express or over 200 lines is not checked.
- Left out: GNU extensions, more than one file, UB the sanitizers find, implementation-defined results, and programs gcc or clang reject as C11.
