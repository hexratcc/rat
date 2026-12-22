#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("zlib")
s.require_checkout()
zlib = s.here / "zlib"
BENCHES = {
    "deflate": (600, "20066"),
    "inflate": (8000, "20066"),
}


def suite():
    s.flags = [f"-I{zlib}"]
    s.compile("lib", zlib.glob("*.c"))
    for test in ("example", "minigzip", "infcover"):
        s.build_test(zlib / "test" / f"{test}.c")
    s.run("example", [s.dir / "example", s.dir / "tmp.gz"])
    s.run("infcover", [s.dir / "infcover"])
    data = b"hello world\n"
    packed = s.call([s.dir / "minigzip"], input=data, capture_output=True)
    unpacked = s.call([s.dir / "minigzip", "-d"], input=packed.stdout, capture_output=True)
    good = packed.returncode == 0 and unpacked.returncode == 0 and unpacked.stdout == data
    s.check("minigzip", good, "roundtrip did not reproduce the input")


def rows():
    # gcc 14+ rejects the implicit read and write in gz*.c without it
    s.flags = [f"-I{zlib}", "-DHAVE_UNISTD_H"]
    s.compile("lib", zlib.glob("*.c"))
    exe = s.build_test(s.here / "bench.c")
    for mode, (rounds, size) in BENCHES.items():

        def sample():
            result, took = s.timed([exe, mode, rounds, zlib / "deflate.c"], capture_output=True, text=True)
            return took if result.returncode == 0 and result.stdout.strip() == size else None

        yield mode, sample


s.for_levels(suite, rows)
