#!/usr/bin/env python3
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("polybench")
s.require_checkout()
poly = s.here / "polybench"
KERNELS = {src.stem: src.parent for src in sorted(poly.glob("*/**/*.c")) if src.parent.name == src.stem}

BENCH = {
    "gemm": ["-DLARGE_DATASET"],
    "3mm": ["-DLARGE_DATASET"],
    "syr2k": ["-DLARGE_DATASET"],
    "ludcmp": ["-DLARGE_DATASET"],
    "jacobi-2d": ["-DLARGE_DATASET"],
    "seidel-2d": ["-DTSTEPS=100", "-DN=1000"],
    "fdtd-2d": ["-DLARGE_DATASET"],
    "heat-3d": ["-DLARGE_DATASET"],
    "floyd-warshall": ["-DN=1200"],
    "nussinov": ["-DN=2000"],
    "correlation": ["-DLARGE_DATASET"],
}

# dump floats and doubles exactly, the stock "%0.2lf " hides errors under 0.005
WRAPPER = """#include "{kdir}/{name}.h"
#ifndef DATA_TYPE_IS_INT
#undef DATA_PRINTF_MODIFIER
#define DATA_PRINTF_MODIFIER "%a "
#endif
#include "{kdir}/{name}.c"
"""


def build(name, defines, reference=False):
    kdir = KERNELS[name].resolve()
    wrap = s.dir / f"{name}-wrap.c"
    wrap.write_text(WRAPPER.format(kdir=kdir, name=name))
    srcs = [poly / "utilities/polybench.c", wrap]
    flags = [f"-I{poly}/utilities", f"-I{kdir}", *defines]
    if reference:
        return s.build_reference(f"{name}-ref", srcs, flags)
    s.flags = flags
    s.compile(f"obj-{name}", srcs)
    return s.link(name, sorted((s.dir / f"obj-{name}").glob("*.o")))


def dump(exe, out):
    with open(out, "wb") as arrays:
        return s.call([exe], stdout=subprocess.DEVNULL, stderr=arrays).returncode


def matches_reference(name, defines):
    defines = [*defines, "-DPOLYBENCH_DUMP_ARRAYS"]
    ours, theirs = s.dir / f"{name}.dump", s.out / s.level / f"{name}-ref.dump"
    mine = build(name, defines)
    if not theirs.is_file() and dump(build(name, defines, reference=True), theirs) != 0:
        return False
    return dump(mine, ours) == 0 and ours.read_bytes() == theirs.read_bytes()


def suite():
    s.ldlibs = ["-lm"]
    for name in KERNELS:
        with s.must_build(name):
            s.check(name, matches_reference(name, ["-DMINI_DATASET"]), "arrays differ from the gcc reference")


def rows():
    s.ldlibs = ["-lm"]
    for name, dataset in BENCH.items():
        with s.must_build(f"{s.cc} {name}"):
            if not matches_reference(name, dataset):
                s.fail(f"{s.cc} {name}", "arrays differ from the gcc reference")
                continue
            exe = build(name, ["-DPOLYBENCH_TIME", *dataset])

            def sample():
                return s.reported(r"^([\d.]+)$", [exe])

            yield name, sample


s.for_levels(suite, rows)
