#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("scimark2")
scimark = s.here / "scimark2"
SRCS = ("FFT.c", "LU.c", "MonteCarlo.c", "Random.c", "SOR.c", "SparseCompRow.c", "Stopwatch.c", "array.c")
KERNELS = {
    "fft": (100, 40000),
    "sor": (20, 20000),
    "montecarlo": (100000, 100000000),
    "sparse": (100, 300000),
    "lu": (10, 5000),
}


def build(reference=False):
    srcs = [s.here / "driver.c", *(scimark / src for src in SRCS)]
    if reference:
        return s.build_reference("scimark2-ref", srcs, [f"-I{scimark}"])
    s.flags = [f"-I{scimark}"]
    s.ldlibs = ["-lm"]
    s.compile(".", srcs)
    return s.link("scimark2", sorted(s.dir.glob("*.o")))


def run(exe, kernel, cycles):
    result = s.logged([exe, kernel, cycles])
    lines = result.stdout.splitlines()
    return lines if result.returncode == 0 and len(lines) == 2 else None


def suite():
    mine, ref = build(), build(reference=True)
    for kernel, (test_cycles, _) in KERNELS.items():
        ours, theirs = run(mine, kernel, test_cycles), run(ref, kernel, test_cycles)
        good = ours and theirs and ours[0] == theirs[0]
        s.check(kernel, good, "checksum differs from the gcc reference")


def rows():
    mine, ref = build(), build(reference=True)
    for kernel, (_, bench_cycles) in KERNELS.items():
        theirs = run(ref, kernel, bench_cycles)

        def sample():
            ours = run(mine, kernel, bench_cycles)
            return float(ours[1]) if ours and theirs and ours[0] == theirs[0] else None

        yield kernel, sample


s.for_levels(suite, rows)
