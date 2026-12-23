#!/usr/bin/env python3
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("coremark")
s.require_checkout()
coremark = s.here / "coremark"
SRCS = ("core_list_join.c", "core_main.c", "core_matrix.c", "core_state.c", "core_util.c", "posix/core_portme.c")
TEST = "coremark (s/100k iters)"


def build():
    s.flags = [f"-I{coremark}", f"-I{coremark}/posix", "-DPERFORMANCE_RUN=1", "-DUSE_CLOCK=1", "-DITERATIONS=0", '-DFLAGS_STR="-O1"']
    s.compile(".", [coremark / src for src in SRCS])
    return s.link("coremark", sorted(s.dir.glob("*.o")))


# final iteration count plus the 10, 100, ... runs that calibrated it, see core_main.c
# final = calibrated * (1 + 10 / seconds), so stripping trailing zeros leaves that factor
def iterations_run(final):
    calibrated = final // int(str(final).rstrip("0"))
    return final + (10 * calibrated - 10) // 9


def suite():
    result = s.logged([build()])
    good = result.returncode == 0 and "Correct operation validated" in result.stdout
    s.check("validated", good, f"see {s.dir}/build.log")


def rows():
    exe = build()

    def sample():
        result = s.logged([exe])
        rate = re.search(r"Iterations/Sec   : ([\d.]+)", result.stdout)
        iters = re.search(r"Iterations       : (\d+)", result.stdout)
        if result.returncode != 0 or not rate or not iters or "Correct operation validated" not in result.stdout:
            return None
        # counters per 100k iterations too
        s.scale = 100000 / iterations_run(int(iters.group(1)))
        # seconds per 100k iterations, so lower is better like the rest
        return 100000 / float(rate.group(1))

    yield TEST, sample


s.for_levels(suite, rows)
