#!/usr/bin/env python3
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("llvm-bench")
PROGRAMS = sorted(s.here.glob("*/*.c"))
BENCH = (
    "Shootout/fib2",
    "Shootout/hash",
    "Shootout/heapsort",
    "Shootout/sieve",
    "McGill/queens",
    "Linpack/linpack-pc",
    "Misc/fp-convert",
    "Misc/matmul_f64_4x4",
    "Misc/richards_benchmark",
    "Misc/whetstone",
)


def build(src, defines):
    s.flags = defines
    s.ldlibs = ["-lm"]
    s.compile(src.parent.name, [src])
    return s.link(f"{src.parent.name}/{src.stem}", [s.dir / src.parent.name / (src.stem + ".o")])


# exptree reads stdin, an open one would hang it
def run(exe):
    result, took = s.timed([exe], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return result.stdout + f"exit {result.returncode}\n".encode(), took


def reference(src, small):
    small_ref = src.with_suffix(".reference_output.small")
    if small and small_ref.is_file():
        return small_ref.read_bytes()
    return src.with_suffix(".reference_output").read_bytes()


def suite():
    for src in PROGRAMS:
        test = f"{src.parent.name}/{src.stem}"
        with s.must_build(test):
            out, _ = run(build(src, ["-DSMALL_PROBLEM_SIZE"]))
            s.check(test, out == reference(src, small=True), "output differs from reference_output")


def rows():
    for test in BENCH:
        src = s.here / f"{test}.c"
        with s.must_build(f"{s.cc} {test}"):
            exe = build(src, [])

            def sample():
                out, took = run(exe)
                return took if out == reference(src, small=False) else None

            yield test, sample


s.for_levels(suite, rows)
