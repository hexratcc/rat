#!/usr/bin/env python3
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("softfloat")
s.require_checkout()
softfloat = s.here / "softfloat"
testfloat = s.here / "testfloat"
# s_*M helpers serve builds without SOFTFLOAT_FAST_INT64, except these
KEEP_M = ("s_add256M", "s_sub256M", "s_mul128To256M", "s_shiftRightJam256M")
MAINS = ("testsoftfloat", "slowfloat", "timesoftfloat")
OTHERS = ("testfloat", "subjfloat_functions", "testfloat_gen", "genLoops", "testfloat_ver", "verLoops")
ROUNDING = ("-rnear_even", "-tininessafter")
OPS = ("f32_add", "f64_mul", "f64_div", "f128_mul")


def fast_int64(src):
    return not re.match(r"s_\w*M(To|By|$)", src.stem) or src.stem in KEEP_M


def build():
    source = softfloat / "source"
    s.flags = [f"-I{s.here}", f"-I{source}/8086-SSE", f"-I{source}/include", "-DSOFTFLOAT_FAST_INT64", "-DSOFTFLOAT_ROUND_ODD", "-DINLINE_LEVEL=5", "-DSOFTFLOAT_FAST_DIV32TO16", "-DSOFTFLOAT_FAST_DIV64TO32"]
    s.compile("softfloat", [src for src in [*source.glob("*.c"), *(source / "8086-SSE").glob("*.c")] if fast_int64(src)])
    s.flags = [f"-I{s.here}", f"-I{testfloat}/source", f"-I{source}/include", "-DFLOAT16", "-DBFLOAT16", "-DFLOAT64", "-DEXTFLOAT80", "-DFLOAT128", "-DFLOAT_ROUND_ODD"]
    s.compile("testfloat", [src for src in (testfloat / "source").glob("*.c") if src.stem not in MAINS + OTHERS])
    s.compile("main", [testfloat / "source" / f"{name}.c" for name in MAINS])
    objs = [*sorted((s.dir / "softfloat").glob("*.o")), *sorted((s.dir / "testfloat").glob("*.o"))]
    test = s.link("testsoftfloat", [s.dir / "main/testsoftfloat.o", s.dir / "main/slowfloat.o", *objs])
    timer = s.link("timesoftfloat", [s.dir / "main/timesoftfloat.o", *objs])
    return test, timer


def suite():
    test, _ = build()
    s.run("all1", [test, "-all1"])
    s.run("all2", [test, "-all2"])
    # 6M cases per rounding mode, so only one
    s.run("f64_mulAdd", [test, *ROUNDING, "f64_mulAdd"])


def rows():
    checker, timer = build()
    for op in OPS:
        test = f"{op} (s/100M ops)"
        if s.logged([checker, *ROUNDING, op]).returncode != 0:
            s.fail(f"{s.cc} {test}", f"testsoftfloat found errors, see {s.dir}/build.log")
            continue

        def sample():
            result = s.logged([timer, *ROUNDING, op])
            rate = re.search(r"([\d.]+) Mop/s", result.stdout)
            if result.returncode != 0 or not rate:
                return None
            # a calibration loop runs about 1 s, then the timed loop the same count
            s.scale = 50 / float(rate.group(1))
            return 100 / float(rate.group(1))

        yield test, sample


s.for_levels(suite, rows)
