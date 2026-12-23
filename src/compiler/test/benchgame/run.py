#!/usr/bin/env python3
import hashlib
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("benchgame")
programs = s.here / "programs"
output = s.here / "output"

TESTS = {
    "binarytrees": ("10", "binarytrees-output.txt"),
    "fannkuchredux": ("7", "fannkuchredux-output.txt"),
    "fasta": ("1000", "fasta-output.txt"),
    "mandelbrot": ("200", "mandelbrot-output.pbm"),
    "nbody": ("1000", "nbody-output.txt"),
    "revcomp": ("0", "revcomp-output.txt"),
    "spectralnorm": ("100", "spectralnorm-output.txt"),
}

BENCH = {
    "binarytrees": ("18", "04083ec3542623e5258db423ba0d7ee5"),
    "fannkuchredux": ("11", "9bb8443483508bce7fb9dc04e0d50374"),
    "fasta": ("10000000", "4e7070a71ab4b6722e0ae4859d3a2367"),
    "fasta-2": ("25000000", "fd55b9e8011c781131046b6dd87511e1"),
    "mandelbrot-8": ("4000", "9ef33c29e6913ffe3c5803ea97544851"),
    "mandelbrot-9": ("6000", "7dd6d56ab21148f6da5f442071edc5ba"),
    "nbody": ("20000000", "2a240a04dd4b4d96057a48ce5f90c7d1"),
    "revcomp-4": ("0", "86befdda368165b26e6ef16620037658"),
    "spectralnorm-8": ("4000", "1584fbeab0a952f314fbf0fd7621885f"),
}


def build(name):
    s.ldlibs = ["-lm"]
    s.compile(".", [programs / f"{name}.c"])
    return s.link(name, [s.dir / f"{name}.o"])


def run(name, exe, arg, revcomp_input):
    stdin = revcomp_input if name.startswith("revcomp") else os.devnull
    with open(stdin, "rb") as feed:
        return s.timed([exe, arg], stdin=feed, capture_output=True)


def suite():
    for src in sorted(programs.glob("*.c")):
        arg, expected = TESTS[src.stem.split("-")[0]]
        with s.must_build(src.stem):
            result, _ = run(src.stem, build(src.stem), arg, output / "fasta-output.txt")
            good = result.returncode == 0 and result.stdout == (output / expected).read_bytes()
            s.check(src.stem, good, "output differs from the official one")


def rows():
    fasta = s.build_reference("fasta-ref", [programs / "fasta-2.c"])
    revcomp_input = s.dir / "revcomp-input.txt"
    with open(revcomp_input, "wb") as feed:
        s.call([fasta, BENCH["fasta-2"][0]], stdout=feed)
    for name, (arg, digest) in BENCH.items():
        with s.must_build(f"{s.cc} {name}"):
            exe = build(name)

            def sample():
                result, took = run(name, exe, arg, revcomp_input)
                good = result.returncode == 0 and hashlib.md5(result.stdout).hexdigest() == digest
                return took if good else None

            yield name, sample
    revcomp_input.unlink()


s.for_levels(suite, rows)
