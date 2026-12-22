#!/usr/bin/env python3
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("c-ray")
s.require_checkout()
cray = s.here / "c-ray"


def build(reference=False):
    src = cray / "c-ray-f.c"
    if reference:
        return s.build_reference("cray-ref", [src])
    s.compile(".", [src])
    return s.link("cray", [s.dir / "c-ray-f.o"])


def render(exe, size, out):
    with open(cray / "scene") as scene:
        return s.exe([exe, "-s", size, "-o", out], stdin=scene, capture_output=True, text=True)


def suite():
    s.ldlibs = ["-lm"]
    mine, ref = build(), build(reference=True)
    ours, theirs = s.dir / "out.ppm", s.dir / "ref.ppm"
    good = render(mine, "800x600", ours).returncode == 0 and render(ref, "800x600", theirs).returncode == 0
    good = good and ours.is_file() and ours.read_bytes() == theirs.read_bytes()
    s.check("render", good, "image differs from the gcc reference")


def rows():
    s.ldlibs = ["-lm"]
    exe = build()

    def sample():
        result = render(exe, "3200x2400", s.dir / "out.ppm")
        took = re.search(r"\((\d+) milliseconds\)", result.stderr)
        if result.returncode != 0 or not took:
            return None
        return int(took.group(1)) / 1000

    yield "render", sample


s.for_levels(suite, rows)
