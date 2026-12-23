# Computer Language Benchmarks Game (imported)

- Upstream: https://salsa.debian.org/benchmarksgame-team/benchmarksgame at commit `40296663ed350d5fe4a6ab5e367bab61cb77c219`.
- Programs: from `public/download/benchmarksgame-sourcecode.zip`, sha256 `aabcf6726cdc14f0f45b99e5daba48584f94bbb48883fd3711a1d040474d1cb4`. `programs/NAME-N.c` is `NAME/NAME.gcc-N.gcc`, unchanged.
- Expected values: `output/` has the official `public/download/*-output.*`. The revcomp input is `fasta-output.txt`.
- License: BSD-3-Clause, Copyright (c) 2004-2008 Brent Fulgham, 2005-2024 Isaac Gouy, see `LICENSE`.
- Left out: threads, OpenMP, vector code, other libraries, and programs that rat's headers or gcc and clang reject.
