# llvm-test-suite benchmarks (imported)

- Upstream: https://github.com/llvm/llvm-test-suite, `SingleSource/Benchmarks` at commit `d4ab52105d7400f270c29fc223713c8662a692b0`, unchanged.
- License: Apache-2.0 WITH LLVM-exception, see `LICENSE.TXT`, except for the files below. `Stanford/`, `Shootout/`, `Linpack/` and the rest of `McGill/` have no notice of their own.
- `CoyoteBench/` (Scott Robert Ladd) and `McGill/queens.c` are public domain.
- `Misc/whetstone.c` is Copyright 1998 Painter Engineering, Inc. and gives no right to modify, so keep it byte for byte. See `Misc/LICENSE.TXT`.
- `Misc/salsa20.c` is by Daniel J. Bernstein, who states that Salsa20 is free for everyone to use.
- Left out: C++, extensions, implicit `int`, UB the sanitizers find, headers rat lacks, output that needs a tolerance, third-party `Misc/` code with no license statement, and `Misc/himenobmtxpa.c` and `Misc/lowercase.c` for LGPL.
