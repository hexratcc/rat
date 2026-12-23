#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("cjson")
s.require_checkout()
if s.bench_mode:
    sys.exit(0)  # no benchmarks here
cjson = s.here / "cjson"
tests = cjson / "tests"
UNITY_TESTS = sorted(src for src in tests.glob("*.c") if src.stem != "unity_setup")


def suite():
    s.flags = ["-DENABLE_LOCALES", f"-I{cjson}", f"-I{tests}/unity/src"]
    s.compile("lib", [cjson / "cJSON_Utils.c", tests / "unity/src/unity.c"])
    for src in UNITY_TESTS:
        s.run(src.stem, [s.build_test(src).resolve()], cwd=tests)


s.for_levels(suite)
