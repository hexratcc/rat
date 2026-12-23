#!/usr/bin/env python3
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("coremark-pro")
s.require_checkout()
cmpro = s.here / "coremark-pro"
kernels = cmpro / "benchmarks"
FLAGS = [f"-I{cmpro}/mith/include", f"-I{cmpro}/mith/al/include", "-std=gnu99", "-DNDEBUG", "-DHOST_EXAMPLE_CODE=1", "-DUSE_SINGLE_CONTEXT=1", "-DUSE_CLOCK=1", "-DHAVE_SYS_STAT_H=1", "-DGCC_INLINE_MACRO=1", "-DNO_RESTRICT_QUALIFIER=1", "-DEE_SIZEOF_INT=4", "-DEE_SIZEOF_LONG=8", "-DEE_SIZEOF_PTR=8", "-DEE_PTR_ALIGN=8"]
MITH = [*cmpro.glob("mith/src/*.c"), *cmpro.glob("mith/al/src/*.c")]
CJPEG = ("bmark_lite.c", "bm_lib.c", "cdjpeg.c", "cjpeg.c", "filedata.c", "jcapimin.c", "jcapistd.c", "jccoefct.c", "jccolor.c", "jcdctmgr.c", "jchuff.c", "jcinit.c", "jcmainct.c", "jcmarker.c", "jcmaster.c", "jcomapi.c", "jcparam.c", "jcprepct.c", "jcsample.c", "jdatadst.c", "jerror.c", "jfdctint.c", "jmemansi.c", "jmemmgr.c", "jutils.c", "rdbmp.c", "data/Rose256_bmp.c", "data/goose_bmp.c")
CORE = sorted(src.name for src in kernels.glob("core/*.c"))
LINPACK = ("linpack.c", "ref/inputs_f64.c")
LOOPS = ("loops.c", "ref/100.c", "ref/100k.c", "ref/100kdot.c", "ref/10k.c", "ref/10kdot.c", "ref/1k.c", "ref/1kdot.c", "ref/32.c")
NNET = ("nnet.c", "ref/1letter.c", "ref/letters.c")
FFT = ("fft_radix2.c", "ref/2K.c", "ref/32K.c", "ref/4K.c", "ref/data3_big.c", "ref/data4_mid.c", "ref/data5_small.c")
ZIP = ("zip_darkmark.c", *(f"zlib-1.2.8/{name}.c" for name in ("adler32", "compress", "crc32", "deflate", "gzclose", "gzlib", "infback", "inffast", "inflate", "inftrees", "trees", "uncompr", "zutil")))

WORKLOADS = {
    "cjpeg": ("cjpeg-rose7-preset", "consumer_v2/cjpeg", CJPEG, ["-DUSE_PRESET=1", "-DSELECT_PRESET_ID=1", f"-I{kernels}/consumer_v2/cjpeg/data"], [], 250),
    "core": ("core", "core", CORE, ["-DUSE_CRC_TABLE=1"], [], 2),
    "linear_alg": ("linear_alg-mid-100x100-sp", "fp/linpack", LINPACK, [], ["-DUSE_FP32"], 250),
    "loops": ("loops-all-mid-10k-sp", "fp/loops", LOOPS, [], ["-DUSE_FP32"], 10),
    "nnet": ("nnet_test", "fp/nnet", NNET, [], [], 15),
    "parser": ("parser-125k", "darkmark/parser", ("ezxml.c", "parser.c"), ["-DEZXML_NOMMAP=1"], [], 80),
    "radix2": ("radix2-big-64k", "fp/fft_radix2", FFT, [], [], 500),
    "sha": ("sha-test", "darkmark/sha", ("sha256.c", "shabench.c"), [], [], 250),
    "zip": ("zip-test", "darkmark/zip", ZIP, ["-DMITH_MEMORY_ONLY_VERSION=1", f"-I{kernels}/darkmark/zip/zlib-1.2.8"], [], 150),
}


def build_mith():
    s.flags = FLAGS
    s.ldlibs = ["-lm"]
    s.compile("mith", MITH)


def build(row):
    workload, kdir, srcs, kflags, wflags, _ = WORKLOADS[row]
    srcs = [kernels / kdir / src for src in srcs]
    s.flags = [*FLAGS, f"-I{kernels}/{kdir}", *kflags]
    s.compile(f"obj-{row}", srcs)
    s.flags = [*FLAGS, *wflags]
    s.compile(f"obj-{row}", [cmpro / "workloads" / workload / f"{workload}.c"])
    return s.link(row, [*sorted((s.dir / f"obj-{row}").glob("*.o")), *sorted((s.dir / "mith").glob("*.o"))])


# -v1 checks every item against its reference, parser only prints ERROR there
def verified(exe):
    result = s.logged([exe, "-v1"])
    fails = re.findall(r":fails=(\d+)", result.stdout)
    return result.returncode == 0 and "-- Done:" in result.stdout and "ERROR" not in result.stdout and fails and all(count == "0" for count in fails)


def suite():
    build_mith()
    for row in WORKLOADS:
        with s.must_build(row):
            s.check(row, verified(build(row)), f"verification failed, see {s.dir}/build.log")


def rows():
    build_mith()
    for row, (workload, *_, iterations) in WORKLOADS.items():
        with s.must_build(f"{s.cc} {row}"):
            exe = build(row)
            if not verified(exe):
                s.fail(f"{s.cc} {row}", f"verification failed, see {s.dir}/build.log")
                continue

            def sample():
                result = s.logged([exe, "-v0", f"-i{iterations}"])
                took = re.search(rf"-- {workload}:time\(secs\)=\s*([\d.]+)", result.stdout)
                if result.returncode != 0 or "ERRORS" in result.stdout or not took:
                    return None
                return float(took.group(1))

            yield row, sample


s.for_levels(suite, rows)
