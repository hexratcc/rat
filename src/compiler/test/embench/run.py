#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("embench")
s.require_checkout()
embench = s.here / "embench"

BENCHMARKS = {
    "aha-mont64": 2000,
    "crc32": 1700,
    "depthconv": 550,
    "edn": 1700,
    "huffbench": 2800,
    "matmult-int": 3300,
    "md5sum": 3200,
    "nettle-aes": 1700,
    "nettle-sha256": 2100,
    "nsichneu": 2600,
    "picojpeg": 2300,
    "qrduino": 2100,
    "sglib-combined": 1700,
    "slre": 2200,
    "statemate": 1400,
    "tarfind": 8000,
    "ud": 2700,
    "wikisort": 4000,
    "xgboost": 760,
}

TEST_SCALE = 12  # xgboost verify divides the scale by 12


def build(name, scale):
    # wikisort's bool typedef breaks in c23, the gcc 15 default
    s.flags = ["-std=c99", f"-I{embench}/support", f"-DGLOBAL_SCALE_FACTOR={scale}", "-DWARMUP_HEAT=1"]
    s.ldlibs = ["-lm"]
    srcs = [*(embench / "src" / name).glob("*.c"), embench / "support/main.c", embench / "support/beebsc.c", s.here / "board.c"]
    s.compile(f"obj-{name}", srcs)
    return s.link(name, sorted((s.dir / f"obj-{name}").glob("*.o")))


def suite():
    for name in BENCHMARKS:
        with s.must_build(name):
            s.run(name, [build(name, TEST_SCALE)])


def rows():
    for name, scale in BENCHMARKS.items():
        with s.must_build(f"{s.cc} {name}"):
            exe = build(name, scale)

            def sample():
                return s.reported(r"elapsed: ([\d.]+)", [exe])

            yield name, sample


s.for_levels(suite, rows)
