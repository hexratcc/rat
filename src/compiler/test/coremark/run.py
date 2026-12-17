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


def run(exe):
    result = s.exe([exe], capture_output=True, text=True)
    s.log(result.stdout + result.stderr)
    return result


def suite():
    result = run(build())
    if result.returncode == 0 and "Correct operation validated" in result.stdout:
        s.ok("validated")
    else:
        s.fail("validated", f"see {s.dir}/build.log")


def bench():
    results = {}
    for cc in ("rat", *lib.host_compilers()):
        s.use(cc)
        try:
            exe = build()
        except lib.BuildError:
            s.fail(f"{cc} build", f"see {s.dir}/build.log")
            continue
        def sample(exe=exe):
            result = run(exe)
            rate = re.search(r"Iterations/Sec   : ([\d.]+)", result.stdout)
            iters = re.search(r"Iterations       : (\d+)", result.stdout)
            if result.returncode != 0 or not rate or not iters or "Correct operation validated" not in result.stdout:
                return None
            # counters per 100k iterations too
            s.scale = 100000 / iterations_run(int(iters.group(1)))
            # seconds per 100k iterations, so lower is better like the rest
            return 100000 / float(rate.group(1))

        t = s.bench_min(TEST, sample)
        if t is None:
            s.fail(f"{cc} run", f"see {s.dir}/build.log")
        else:
            results.setdefault(TEST, {})[cc] = round(t, 3)
    if not s.quiet:
        lib.bench_header()
    s.compare(results)


s.for_levels(bench if s.bench_mode else suite)
