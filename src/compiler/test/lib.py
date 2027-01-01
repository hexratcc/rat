import os
import re
import shutil
import statistics
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from contextlib import contextmanager
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
BASE = ["-D_DEFAULT_SOURCE"]
BENCH_NAME_W = 40
BENCH_VAL_W = 10
BENCH_CCS = ("rat", "gcc", "clang")
COMPILE_REPS = 3
# counted per bench run with `bench perf`, user space only
PERF_EVENTS = ("instructions:u", "cycles:u", "branch-misses:u")
TIMEOUT = 600
HOSTCC = os.environ.get("HOSTCC", "cc")


class BuildError(Exception):
    pass


def parse_args(argv):
    jobs, quiet, bench, perf, reps, rest = os.cpu_count(), False, False, False, 10, []
    args = iter(argv)
    for arg in args:
        if arg == "-q":
            quiet = True
        elif arg == "bench":
            bench = True
        elif arg == "perf":
            perf = True
        elif arg == "-j":
            jobs = int(next(args))
        elif arg.startswith("-j"):
            jobs = int(arg[2:])
        elif arg == "-r":
            reps = int(next(args))
        elif arg.startswith("-r"):
            reps = int(arg[2:])
        else:
            rest.append(arg)
    return jobs, quiet, bench, perf, reps, rest


def perf_metrics(counts):
    insn, cycles = counts["instructions:u"], counts["cycles:u"]
    return {"insn(G)": insn / 1e9, "cycles(G)": cycles / 1e9, "IPC": insn / cycles, "br-miss(M)": counts["branch-misses:u"] / 1e6}


def check_perf():
    if not shutil.which("perf"):
        sys.exit("bench perf needs perf on PATH")
    probe = subprocess.run(["perf", "stat", "-e", "instructions:u", "true"], capture_output=True, text=True)
    if probe.returncode != 0:
        sys.exit(f"bench perf cannot count, perf says\n{probe.stderr.strip()}")


def print_failures(failures):
    if failures:
        print("\n=== failures ===")
    for failure in failures:
        print(f"FAIL  {failure}")


def host_compilers():
    return [cc for cc in ("gcc", "clang") if shutil.which(cc)]


def tool(env, default):
    path = Path(os.environ.get(env, default))
    if not os.access(path, os.X_OK):
        sys.exit(f"missing {path}, run make")
    return path


def bench_header():
    print(" " * 6 + "seconds".ljust(BENCH_NAME_W) + "".join(f"{cc:>{BENCH_VAL_W}}" for cc in BENCH_CCS), flush=True)


def bench_row(tag, label, values):
    row = f"{tag:<6}" + label.ljust(BENCH_NAME_W)
    for cc in BENCH_CCS:
        row += f"{round(values[cc], 3):>{BENCH_VAL_W}g}" if cc in values else f"{'-':>{BENCH_VAL_W}}"
    print(row, flush=True)


class BenchTotals:
    def __init__(self):
        self.seconds = {}  # cc -> seconds of every row
        self.klines = {}  # cc -> 1000 source lines it compiled
        self.compile_seconds = {}

    def add_seconds(self, cc, seconds):
        self.seconds.setdefault(cc, []).append(seconds)

    def add_compile(self, cc, klines, seconds):
        self.klines[cc] = self.klines.get(cc, 0) + klines
        self.compile_seconds[cc] = self.compile_seconds.get(cc, 0) + seconds

    def show(self, tag, prefix):
        bench_row(tag, f"{prefix}total", {cc: sum(rows) for cc, rows in self.seconds.items()})
        bench_row(tag, f"{prefix}geomean", {cc: statistics.geometric_mean(rows) for cc, rows in self.seconds.items()})
        bench_row(tag, f"{prefix}klines", self.klines)
        bench_row(tag, f"{prefix}compile seconds", self.compile_seconds)
        bench_row(tag, f"{prefix}compile klines/s", {cc: self.klines[cc] / seconds for cc, seconds in self.compile_seconds.items()})


class Suite:
    def __init__(self, name):
        os.chdir(ROOT)  # every path below is repo-relative
        self.name = name
        self.here = Path("src/compiler/test") / name
        self.out = Path("build/test") / name
        self.jobs, self.quiet, self.bench_mode, perf, self.reps, self.args = parse_args(sys.argv[1:])
        self.perf = perf and self.bench_mode
        if self.perf:
            check_perf()
        self.counters = {}  # counters of the last exe() run
        self.scale = 1.0  # a sample sets it when its metric is per unit of work
        self.perf_rows = {}  # test -> cc -> counters of its fastest sample
        self.ratcc = tool("RATCC", "bin/cc")
        self.passed = 0
        self.benches = 0
        self.totals = BenchTotals()
        self.failures = []
        self.level = ""
        self.cc = "rat"
        self.dir = Path()
        self.flags = []
        self.ldlibs = []

    def require_checkout(self):
        sub = self.here / self.name
        if not sub.is_dir() or not any(sub.iterdir()):
            sys.exit(f"{self.name} is not checked out, run: git submodule update --init")

    def ok(self, test):
        print(f"PASS  {self.name}/{self.level}/{test}", flush=True)
        self.passed += 1

    def fail(self, test, reason):
        print(f"FAIL  {self.name}/{self.level}/{test}: {reason}", flush=True)
        self.failures.append(f"{self.name}/{self.level}/{test}")

    def check(self, test, good, reason):
        if good:
            self.ok(test)
        else:
            self.fail(test, reason)

    @contextmanager
    def must_build(self, test):
        try:
            yield
        except BuildError:
            self.fail(test, f"build, see {self.dir}/build.log")

    def reset(self, dir):
        self.dir = dir
        shutil.rmtree(dir, ignore_errors=True)
        dir.mkdir(parents=True)
        self.flags = []
        self.ldlibs = []

    def use(self, cc):
        self.cc = cc
        self.reset(self.out / self.level / cc)

    # timeout(1) also kills the children, perf and the exe under it
    def call(self, cmd, **kwargs):
        if kwargs.get("text"):
            kwargs["errors"] = "replace"  # a miscompiled program can print any bytes
        limited = ["timeout", "-v", "-k", "10", TIMEOUT, *cmd]
        return subprocess.run([str(part) for part in limited], **kwargs)

    def exe(self, cmd, **kwargs):
        if not self.perf:
            return self.call(cmd, **kwargs)
        stat = (self.dir / "perf.csv").resolve()  # the exe may run in another cwd
        perf = ["perf", "stat", "-x,", "-e", ",".join(PERF_EVENTS), "-o", stat]
        result = self.call(perf + cmd, **kwargs)
        self.counters = {}
        if not stat.is_file():
            return result
        for line in stat.read_text().splitlines():
            fields = line.split(",")  # value,unit,event,...
            if len(fields) < 3 or not fields[0].isdigit():
                continue  # header, <not counted>, <not supported>
            # hybrid cpus split an event per core type, like cpu_core/instructions:u/
            event = fields[2].strip("/").split("/")[-1]
            if event in PERF_EVENTS:
                self.counters[event] = self.counters.get(event, 0) + int(fields[0])
        return result

    def timed(self, cmd, **kwargs):
        start = time.perf_counter()
        result = self.exe(cmd, **kwargs)
        return result, time.perf_counter() - start

    def logged(self, cmd, **kwargs):
        result = self.exe(cmd, capture_output=True, text=True, **kwargs)
        self.log(result.stdout + result.stderr)
        return result

    def reported(self, pattern, cmd, **kwargs):
        result = self.logged(cmd, **kwargs)
        seconds = re.search(pattern, result.stdout)
        return float(seconds.group(1)) if result.returncode == 0 and seconds else None

    def bench_min(self, test, sample):
        best, best_counters = None, {}
        for _ in range(self.reps):
            self.counters, self.scale = {}, 1.0
            v = sample()
            if v is None:
                return None
            if best is None or v < best:
                best = v
                best_counters = {event: count * self.scale for event, count in self.counters.items()}
        if len(best_counters) == len(PERF_EVENTS) and best_counters["cycles:u"] > 0:
            self.perf_rows.setdefault(test, {})[self.cc] = best_counters
        return best

    # a row is timed before the next one is built
    def bench_all(self, rows):
        results = {}
        for cc in ("rat", *host_compilers()):
            self.use(cc)
            try:
                for test, sample in rows():
                    best = self.bench_min(test, sample)
                    if best is None:
                        self.fail(f"{cc} {test}", f"wrong result or no timing, see {self.dir}/build.log")
                    else:
                        results.setdefault(test, {})[cc] = round(best, 3)
            except BuildError:
                self.fail(f"{cc} build", f"see {self.dir}/build.log")
        if not self.quiet:
            bench_header()
        self.compare(results)

    def compare(self, results):
        for test, vals in results.items():
            bench_row("BENCH", f"{self.name}/{self.level}/{test}", vals)
            for cc, seconds in vals.items():
                self.totals.add_seconds(cc, seconds)
            self.benches += 1
            self.compare_perf(test)
        if results:
            self.totals.show("SUITE", f"{self.name}/{self.level}/")

    def compare_perf(self, test):
        by_cc = {cc: perf_metrics(counts) for cc, counts in self.perf_rows.get(test, {}).items()}
        if not by_cc:
            return
        for label in next(iter(by_cc.values())):
            bench_row("PERF", f"  {label}", {cc: metrics[label] for cc, metrics in by_cc.items()})

    def log(self, text):
        if text:
            self.dir.mkdir(parents=True, exist_ok=True)  # a concurrent run may rm it
            with open(self.dir / "build.log", "a") as f:
                f.write(text)

    # returns the paths of the object files
    def compile(self, sub, srcs):
        out = self.dir / sub
        out.mkdir(parents=True, exist_ok=True)
        srcs = sorted(srcs)

        def command(src):
            obj = out / (src.stem + ".o")
            if self.cc == "rat":
                return [self.ratcc, "-c", f"-{self.level}", *BASE, *self.flags, "-o", obj, src]
            # a host compiler for the bench comparison, without warnings
            return [self.cc, f"-{self.level}", "-w", "-c", *BASE, *self.flags, "-o", obj, src]

        def one(src):
            return self.call(command(src), capture_output=True, text=True)

        with ThreadPoolExecutor(self.jobs) as pool:
            results = list(pool.map(one, srcs))
        for result in results:
            self.log(result.stdout + result.stderr)
        if any(result.returncode != 0 for result in results):
            raise BuildError
        if self.bench_mode:
            for src in srcs:
                self.time_compile(src, command(src))
        return sorted(out / (src.stem + ".o") for src in srcs)

    # one file at a time and without timeout(1), which takes longer than rat on a small file
    def time_compile(self, src, cmd):
        times = []
        for _ in range(COMPILE_REPS):
            start = time.perf_counter()
            subprocess.run(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            times.append(time.perf_counter() - start)
        klines = src.read_bytes().count(b"\n") / 1000
        self.totals.add_compile(self.cc, klines, min(times))

    def host_build(self, cmd):
        result = self.call(cmd, capture_output=True, text=True)
        self.log(result.stdout + result.stderr)
        if result.returncode != 0:
            raise BuildError

    def link(self, name, objs, into=None):
        exe = into or self.dir / name
        self.host_build([HOSTCC, "-no-pie", "-o", exe, *objs, *self.ldlibs])
        return exe

    def build_reference(self, name, srcs, flags=()):
        exe = self.dir / name
        self.host_build(["gcc", "-O1", "-w", "-ffp-contract=off", *flags, *srcs, "-o", exe, "-lm"])
        return exe

    def build_test(self, src):
        self.compile(".", [src])
        return self.link(src.stem, [self.dir / (src.stem + ".o"), *sorted((self.dir / "lib").glob("*.o"))])

    def run(self, test, cmd, stdin=None, cwd=None):
        with open(self.dir / f"{test}.log", "wb") as log:
            result = self.call(cmd, stdin=stdin, cwd=cwd, stdout=log, stderr=log)
        if result.returncode == 0:
            self.ok(test)
        else:
            self.fail(test, f"see {self.dir}/{test}.log")

    def for_levels(self, suite, rows=None):
        if self.bench_mode and not rows:
            sys.exit(0)  # no benchmarks here
        for self.level in ("O1",) if self.bench_mode else ("O0", "O1"):
            self.reset(self.out / self.level)
            try:
                if self.bench_mode:
                    self.bench_all(rows)
                else:
                    suite()
            except BuildError:
                self.fail("build", f"see {self.dir}/build.log")
        if not self.quiet:
            print_failures(self.failures)
            if self.bench_mode:
                print(f"\n{self.benches} benchmarks, {len(self.failures)} failed")
            else:
                print(f"\n{self.passed} passed, {len(self.failures)} failed")
        sys.exit(1 if self.failures else 0)
