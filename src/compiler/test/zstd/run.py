#!/usr/bin/env python3
import hashlib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("zstd")
s.require_checkout()
zstd = s.here / "zstd"
tests = zstd / "tests"

INCLUDES = [s.here, zstd / "lib", zstd / "lib/common", zstd / "lib/compress", zstd / "programs", tests]
DEFINES = ["-DZSTD_NO_INTRINSICS", "-DZSTD_DISABLE_ASM", "-DDYNAMIC_BMI2=0", "-DZSTD_LEGACY_SUPPORT=0"]
LIB_DIRS = ("common", "compress", "decompress", "dictBuilder")
HELPERS = ("programs/datagen.c", "programs/lorem.c", "programs/timefn.c", "programs/util.c", "tests/seqgen.c", "tests/external_matchfinder.c")
CLI = ("benchfn", "benchzstd", "dibio", "fileio", "fileio_asyncio", "zstdcli", "zstdcli_trace")

# -t1 skips the unit tests, they need pthread.h
UPSTREAM_TESTS = {
    "fuzzer": ["-s1", "-t1", "-i100"],
    "zstreamtest": ["-s1", "-t1", "-i100"],
    "roundTripCrash": [zstd / "lib/zstd.h"],
    "invalidDictionaries": [],
    "longmatch": [],
}
GOLDEN_SHA256 = {
    "block-128k.zst": "672003418993584239ec5c79232de911699178ad820cd3ca9779abbfe7f7ba7d",
    "empty-block.zst": "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855",
    "rle-first-block.zst": "30e14955ebf1352266dc2ff8067e68104607e750abb9d3b36582b8af909fcb58",
    "zeroSeq_2B.zst": "03ba204e50d126e4674c005e04d82e84c21366780af1f43bd54a37816b6ab340",
}
DICTIONARY = tests / "golden-dictionaries/http-dict-missing-symbols"
ROUNDTRIP_OPTIONS = (["-1"], ["-3"], ["-19"], ["--ultra", "-22"], ["-3", "-D", DICTIONARY])
COMPRESS_BENCHES = {
    "-1": (100, 64381700),
    "-3": (100, 57017200),
    "-19": (1, 416258),
}
DECOMPRESS_COPIES = 300


def objects(sub):
    return sorted((s.dir / sub).glob("*.o"))


def build_cli():
    s.flags = [*(f"-I{path}" for path in INCLUDES), *DEFINES]
    if s.cc == "rat":
        s.flags.append("-U__x86_64__")  # no inline asm
    s.ldlibs = ["-lm"]
    lib_srcs = [src for part in LIB_DIRS for src in (zstd / "lib" / part).glob("*.c")]
    s.compile("lib", [*lib_srcs, *(zstd / src for src in HELPERS)])
    s.compile("cli", [zstd / f"programs/{name}.c" for name in CLI])
    return s.link("zstd", [*objects("cli"), *objects("lib")])


def build_decodecorpus():
    s.compile(".", [tests / "decodecorpus.c"])
    # decodecorpus.c includes zstd_compress.c
    lib_objs = [obj for obj in objects("lib") if obj.stem != "zstd_compress"]
    return s.link("decodecorpus", [s.dir / "decodecorpus.o", *lib_objs])


def run_cli(cli, *args, stdin=None):
    return s.call([cli, "-q", *args], input=stdin, capture_output=True)


def decodes_golden_frames(cli):
    digests = {}
    for frame in (tests / "golden-decompression").glob("*.zst"):
        result = run_cli(cli, "-d", "-c", frame)
        digests[frame.name] = hashlib.sha256(result.stdout).hexdigest() if result.returncode == 0 else "failed"
    return digests == GOLDEN_SHA256


def rejects_broken_frames(cli):
    frames = (tests / "golden-decompression-errors").glob("*.zst")
    return all(run_cli(cli, "-t", frame).returncode == 1 for frame in frames)


def reproduces(cli, path, options):
    packed = run_cli(cli, *options, "-c", path)
    unpacked = run_cli(cli, *options, "-d", "-c", stdin=packed.stdout)
    return packed.returncode == 0 and unpacked.returncode == 0 and unpacked.stdout == path.read_bytes()


def roundtrips(cli):
    paths = [*sorted((tests / "golden-compression").iterdir()), zstd / "lib/zstd.h"]
    return all(reproduces(cli, path, options) for path in paths for options in ROUNDTRIP_OPTIONS)


def suite():
    cli = build_cli()
    for test, args in UPSTREAM_TESTS.items():
        s.run(test, [s.build_test(tests / f"{test}.c"), *args])
    s.run("decodecorpus", [build_decodecorpus(), "-t", "-s1", "-n100"])
    s.check("golden", decodes_golden_frames(cli) and rejects_broken_frames(cli), "golden frames decoded wrong or not rejected")
    s.check("roundtrip", roundtrips(cli), "cli roundtrip did not reproduce the input")


def bench_input(cli):
    data, frame = s.dir / "input", s.dir / "input.zst"
    data.write_bytes(b"".join(path.read_bytes() for path in sorted((zstd / "lib").rglob("*.[ch]"))))
    frame.write_bytes(run_cli(cli, "-3", "-c", data).stdout)
    if run_cli(cli, "-d", "-c", frame).stdout != data.read_bytes():
        s.log("input.zst does not decode to the input\n")
        raise lib.BuildError
    return data, frame


def time_compress(cli, level, data, copies, packed_size):
    out = s.dir / "out.zst"
    with open(out, "wb") as packed:
        result, seconds = s.timed([cli, "-q", level, "-c", *[data] * copies], stdout=packed)
    good = result.returncode == 0 and out.stat().st_size == packed_size and run_cli(cli, "-t", out).returncode == 0
    return seconds if good else None


def time_decompress(cli, frame):
    result, seconds = s.timed([cli, "-q", "-t", *[frame] * DECOMPRESS_COPIES])
    return seconds if result.returncode == 0 else None


def rows():
    cli = build_cli()
    data, frame = bench_input(cli)
    for level, (copies, packed_size) in COMPRESS_BENCHES.items():

        def compress():
            return time_compress(cli, level, data, copies, packed_size)

        yield f"compress {level}", compress

    def decompress():
        return time_decompress(cli, frame)

    yield "decompress", decompress


s.for_levels(suite, rows)
