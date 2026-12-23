#!/usr/bin/env python3
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("libyaml")
s.require_checkout()
yaml = s.here / "libyaml"
RECORD = """- id: {0}
  name: "item {0}"
  price: {0}.25
  tags: [alpha, beta, 'gamma {0}']
  notes: |
    first line of item {0}
    second line
  owner: {{name: user{0}, active: true}}
  parts:
  - {{sku: a{0}, qty: 1}}
  - {{sku: b{0}, qty: 2}}
"""
RECORDS = 100000
EVENTS = f"SUCCESS ({38 * RECORDS + 6} events)"


def suite():
    s.flags = [f"-I{yaml}/include", "-DHAVE_CONFIG_H", f"-I{s.here}"]
    s.compile("lib", (yaml / "src").glob("*.c"))
    for test in ("test-version", "test-reader", "test-nesting"):
        s.build_test(yaml / "tests" / f"{test}.c")
        s.run(test, [s.dir / test])
    examples = sorted((yaml / "examples").glob("*.yaml"))
    for test in ("run-scanner", "run-parser", "run-loader", "run-emitter", "run-dumper"):
        exe = s.build_test(yaml / "tests" / f"{test}.c")
        result = s.logged([exe, *examples])
        # these exit 0 even after a FAILURE
        passed = len(re.findall("SUCCESS|PASSED", result.stdout))
        s.check(test, result.returncode == 0 and passed == len(examples), f"see {s.dir}/build.log")


def rows():
    s.flags = [f"-I{yaml}/include", "-DHAVE_CONFIG_H", f"-I{s.here}"]
    s.compile("lib", (yaml / "src").glob("*.c"))
    parser = s.build_test(yaml / "tests/run-parser.c")
    reformatter = s.build_test(yaml / "tests/example-reformatter.c")
    doc, out = s.dir / "bench.yaml", s.dir / "reformatted.yaml"
    doc.write_text("".join(RECORD.format(i) for i in range(RECORDS)))

    def parse():
        result, took = s.timed([parser, doc], capture_output=True, text=True)
        return took if result.returncode == 0 and EVENTS in result.stdout else None

    def reformat():
        with open(doc) as stdin, open(out, "w") as stdout:
            result, took = s.timed([reformatter], stdin=stdin, stdout=stdout)
        return took if result.returncode == 0 and out.read_bytes() == doc.read_bytes() else None

    yield "parse", parse
    yield "reformat", reformat


s.for_levels(suite, rows)
