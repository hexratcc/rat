#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("libtommath")
s.require_checkout()
ltm = s.here / "libtommath"
# 28 bit digits, 64 bit ones need a 128 bit mp_word
FLAGS = [f"-I{ltm}", "-DMP_32BIT"]
BENCH = ("mp_montgomery_reduce", "mp_prime_is_prime", "mp_root_n")


def build():
    s.flags = FLAGS
    s.compile("lib", [*ltm.glob("bn_*.c"), ltm / "demo/shared.c", s.here / "stubs.c"])
    s.flags = [*FLAGS, "-Dtime=ltm_fixed_time"]
    return s.build_test(ltm / "demo/test.c")


def suite():
    result = s.logged([build()])
    good = result.returncode == 0 and "Tests OK/NOP/FAIL: 42/0/0" in result.stdout
    s.check("test", good, f"see {s.dir}/build.log")


def rows():
    exe = build()
    for test in BENCH:

        def sample():
            result, took = s.timed([exe, test], capture_output=True, text=True)
            good = result.returncode == 0 and "Tests OK/NOP/FAIL: 1/0/0" in result.stdout
            return took if good else None

        yield test, sample


s.for_levels(suite, rows)
