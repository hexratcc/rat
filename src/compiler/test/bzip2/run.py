#!/usr/bin/env python3
import hashlib
import random
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("bzip2")
s.require_checkout()
bz = s.here / "bzip2"
LIB = ("blocksort.c", "huffman.c", "crctable.c", "randtable.c", "compress.c", "decompress.c", "bzlib.c")
SAMPLES = {"sample1": ("-1", "-d"), "sample2": ("-2", "-d"), "sample3": ("-3", "-ds")}
BENCH_WORDS = 3_000_000
BENCH_MD5 = "f06915263a6ca99afd67ec84f682e555"


def build():
    s.flags = [f"-I{bz}", f"-I{s.here}", "-D_FILE_OFFSET_BITS=64"]
    s.compile("lib", [bz / src for src in LIB])
    return s.build_test(bz / "bzip2.c")


def pipe(exe, flags, src, dst):
    with open(src, "rb") as stdin, open(dst, "wb") as stdout, open(s.dir / "run.log", "ab") as log:
        return s.timed([exe, *flags], stdin=stdin, stdout=stdout, stderr=log)


def file_to_file(dll, flag, src, dst):
    with open(s.dir / "run.log", "ab") as log:
        return s.call([dll, flag, src, dst], stdout=log, stderr=log).returncode


def check(test, code, got, want):
    good = code == 0 and got.is_file() and got.read_bytes() == want.read_bytes()
    s.check(test, good, f"{got} differs from {want}, see {s.dir}/run.log")


def suite():
    exe = build()
    dll = s.build_test(bz / "dlltest.c")
    for name, (pack, unpack) in SAMPLES.items():
        ref, packed = bz / f"{name}.ref", bz / f"{name}.bz2"
        for flag, src, want in ((pack, ref, packed), (unpack, packed, ref)):
            got = s.dir / f"{name}{flag}.out"
            result, _ = pipe(exe, [flag], src, got)
            check(f"{name} {flag}", result.returncode, got, want)
            flag = flag.rstrip("s")  # dlltest has no small mode
            got = s.dir / f"{name}{flag}.dll.out"
            check(f"dlltest {name} {flag}", file_to_file(dll, flag, src, got), got, want)


def bench_input():
    text = s.dir / "input.txt"
    words = (bz / "manual.xml").read_bytes().split()
    rng = random.Random(1)  # only random() is stable across python versions
    text.write_bytes(b" ".join(words[int(rng.random() * len(words))] for _ in range(BENCH_WORDS)))
    return text


def rows():
    exe, text = build(), bench_input()
    packed, unpacked = s.dir / "input.bz2", s.dir / "input.out"

    def compress():
        result, took = pipe(exe, [], text, packed)
        good = result.returncode == 0 and hashlib.md5(packed.read_bytes()).hexdigest() == BENCH_MD5
        return took if good else None

    def decompress():
        result, took = pipe(exe, ["-d"], packed, unpacked)
        good = result.returncode == 0 and unpacked.read_bytes() == text.read_bytes()
        return took if good else None

    yield "compress", compress
    yield "decompress", decompress


s.for_levels(suite, rows)
