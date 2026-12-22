# scc tests (imported)

- Upstream: git://git.simple-cc.org/scc, `tests/cc/execute` at commit `66f99bceac13dc773446a44f22afd4bdc5f895a8`. ISC, see `license`. Some tests come from https://github.com/andrewchambers/qc (MIT).
- Changed: a leading `// expect: 0` line, and `// include-dir: sysinclude` in `0064-sysinclude.c`.
- Left out: copies of `../c-testsuite` cases, more than one file, UB the sanitizers find, and programs gcc or clang reject as C11.
