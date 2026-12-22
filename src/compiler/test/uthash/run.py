#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("uthash")
s.require_checkout()
if s.bench_mode:
    sys.exit(0)  # no benchmarks here
uthash = s.here / "uthash"
tests = uthash / "tests"
# from `make thorough`, but NO_DECLTYPE breaks strict aliasing
CONFIGS = {
    "default": [],
    "bloom": ["-DHASH_BLOOM=16"],
    "debug": ["-DHASH_BLOOM=16", "-DHASH_DEBUG"],
}
# HASH_SELECT takes &dst->hh on a null dst
UB_TESTS = ("test36", "test37", "test92")


def suite():
    srcs = sorted(src for src in tests.glob("test*.c") if src.stem not in UB_TESTS)
    for config, defines in CONFIGS.items():
        s.flags = [f"-I{uthash}/src", *defines]
        s.compile(config, srcs)
        out = s.dir / config
        for src in srcs:
            test = f"{config}/{src.stem}"
            exe = s.link(src.stem, [out / f"{src.stem}.o"], into=out / src.stem).resolve()
            result = s.call([exe], cwd=tests, capture_output=True)
            (out / f"{src.stem}.log").write_bytes(result.stdout + result.stderr)
            good = result.returncode == 0 and result.stdout == src.with_suffix(".ans").read_bytes()
            s.check(test, good, f"see {out}/{src.stem}.log")


s.for_levels(suite)
