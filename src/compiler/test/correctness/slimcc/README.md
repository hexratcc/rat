# slimcc tests (imported)

- Upstream: https://github.com/fuhsnn/slimcc, `test/` at commit `838d9fb56fe33ab18a6a2daf40bc4050acffc039`. MIT, see `license`.
- Changed: a leading `// expect: 0` line. `test/host/common.c` is now `common.h`, included by `test.h`.
- Left out: cases that `../c99` has, GNU extensions, C23, headers rat lacks, UB, implementation-defined results, and programs gcc or clang reject with `-std=gnu11`.
