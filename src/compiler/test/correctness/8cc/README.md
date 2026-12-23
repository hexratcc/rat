# 8cc tests (imported)

- Upstream: https://github.com/rui314/8cc, `test/` at commit `b480958396f159d3794f0d4883172b21438a8597`. MIT, see `license`.
- Changed: a leading `// expect: 0` line. `testmain.c` is now `testmain.h`, included by `test.h`, without the color output that needs `unistd.h`.
- Left out: GNU extensions, UB the sanitizers find, and programs gcc or clang reject as C11.
