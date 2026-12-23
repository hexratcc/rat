#!/usr/bin/env python3
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("monocypher")
s.require_checkout()
mono = s.here / "monocypher"
DIGESTS = {
    "aead": "5ab7590c0c88a0495af48cdd6316c521",
    "blake2b": "67ecbab7b67d88cccab35ffa2ccd9ea3",
    "sha512": "dfc2e6411eae0a8fc5993dcfe20d3eab",
    "argon2i": "a651016dffa61d04a36597f59bc700a1",
    "x25519": "6deeee352cae9023671b80777f98259f",
    "eddsa": "e2fdaa69ea712624201f8d81a45f4bed",
}


def build_lib():
    # vectors.h is generated and not in git, ours is from monocypher-4.0.3.tar.gz
    # bench.c follows tests/speed/speed.c, both are under monocypher/LICENCE.md
    s.flags = [f"-I{mono}/src", f"-I{mono}/src/optional", f"-I{mono}/tests", f"-I{s.here}"]
    s.compile("lib", [mono / "src/monocypher.c", mono / "src/optional/monocypher-ed25519.c", mono / "tests/utils.c"])


def suite():
    build_lib()
    for test in ("test", "tis-ci"):
        s.run(test, [s.build_test(mono / "tests" / f"{test}.c")])


def rows():
    build_lib()
    exe = s.build_test(s.here / "bench.c")
    for name, digest in DIGESTS.items():

        def sample():
            return s.reported(rf"{digest}\nseconds: ([\d.]+)", [exe, name])

        yield name, sample


s.for_levels(suite, rows)
