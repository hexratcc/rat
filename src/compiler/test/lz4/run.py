#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("lz4")
s.require_checkout()
lz4 = s.here / "lz4"
BENCHES = {
    "fast": (4000, "43457"),
    "hc": (300, "32461"),
    "decompress": (15000, "32461"),
}


def suite():
    s.flags = [f"-I{lz4}/lib", f"-I{lz4}/programs", f"-I{lz4}/tests"]
    s.compile("lib", (lz4 / "lib").glob("*.c"))
    for test in ("fuzzer", "frametest", "roundTripTest", "abiTest", "decompress-partial", "decompress-partial-usingDict"):
        s.build_test(lz4 / "tests" / f"{test}.c")
    s.run("fuzzer", [s.dir / "fuzzer", "-i1"])
    s.run("frametest", [s.dir / "frametest", "-i1"])
    s.run("roundTripTest", [s.dir / "roundTripTest", lz4 / "lib/lz4.c"])
    s.run("abiTest", [s.dir / "abiTest", lz4 / "lib/lz4.c"])
    s.run("decompress-partial", [s.dir / "decompress-partial"])
    s.run("decompress-partial-usingDict", [s.dir / "decompress-partial-usingDict"])


def rows():
    s.flags = [f"-I{lz4}/lib"]
    s.compile("lib", (lz4 / "lib").glob("*.c"))
    exe = s.build_test(s.here / "bench.c")
    for mode, (rounds, size) in BENCHES.items():

        def sample():
            result, took = s.timed([exe, mode, rounds, lz4 / "lib/lz4.c"], capture_output=True, text=True)
            return took if result.returncode == 0 and result.stdout.strip() == size else None

        yield mode, sample


s.for_levels(suite, rows)
