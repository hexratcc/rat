# csmith programs (generated)

- Generator: https://github.com/csmith-project/csmith at commit `0cdc710315cfee9035e22ef4363ca479270d1934`. BSD-2-Clause, see `license`.
- Runtime headers: unchanged from that commit, `safe_math.h` is `m4 < runtime/safe_math.m4`.
- `seedN.c` below 1000: `csmith --seed N --max-funcs 4 --max-block-depth 3 --no-packed-struct --concise -o seedN.c`
- `seedN.c` from 1001: `csmith --seed N --no-packed-struct --concise -o seedN.c`
- Changed: a directive block at the top, with the checksum that gcc 15 and clang 21 agree on at `-O0` and `-O2`.
- Kept: seeds that the sanitizers pass, that run under 1 s and have 2 to 40 KiB (first set) or 50 to 100 kB (second set).
