#!/usr/bin/env python3
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("mbedtls")
s.require_checkout()
mbedtls = s.here / "mbedtls"
LIBRARY = (
    "aes", "aria", "asn1parse", "asn1write", "base64", "bignum", "bignum_core", "block_cipher", "camellia", "ccm",
    "chacha20", "chachapoly", "cipher", "cipher_wrap", "cmac", "constant_time", "ctr_drbg", "des", "dhm", "ecdh",
    "ecdsa", "ecjpake", "ecp", "ecp_curves", "entropy", "entropy_poll", "gcm", "hmac_drbg", "md", "md5", "nist_kw",
    "oid", "pkcs5", "platform", "platform_util", "poly1305", "ripemd160", "rsa", "rsa_alt_helpers", "sha1",
    "sha256", "sha3", "sha512",
)
SELFTESTS = (
    "calloc", "md5", "ripemd160", "sha1", "sha224", "sha256", "sha384", "sha512", "sha3", "des", "aes", "gcm", "ccm",
    "nist_kw", "cmac", "chacha20", "poly1305", "chacha20-poly1305", "base64", "mpi", "rsa", "camellia", "aria",
    "ctr_drbg", "hmac_drbg", "ecp", "ecjpake", "dhm", "entropy", "pkcs5",
)
BENCHES = {"sha256": "sha256", "sha3_256": "sha3", "aes_gcm": "gcm", "chachapoly": "chacha20-poly1305"}
UNIT_KIB = 100 * 1024


def build():
    s.flags = [f"-I{mbedtls}/include", f"-I{mbedtls}/library", f"-I{s.here}", '-DMBEDTLS_CONFIG_FILE="config.h"']
    s.compile("lib", [mbedtls / "library" / f"{name}.c" for name in LIBRARY])
    return s.build_test(mbedtls / "programs/test/selftest.c")


def suite():
    selftest = build()
    for test in SELFTESTS:
        s.run(test, [selftest, test])


def rows():
    selftest = build()
    benchmark = s.build_test(mbedtls / "programs/test/benchmark.c")
    for option, check in BENCHES.items():
        test = f"{option} (s/100MiB)"
        if s.logged([selftest, check]).returncode != 0:
            s.fail(f"{s.cc} {test}", f"selftest {check} failed, see {s.dir}/build.log")
            continue

        def sample():
            result = s.logged([benchmark, option])
            rates = [int(rate) for rate in re.findall(r"(\d+) KiB/s", result.stdout)]
            if result.returncode != 0 or not rates or "FAILED" in result.stdout:
                return None
            # one line per key size, each runs 1 s, then 1024 KiB more for its cycle count
            s.scale = UNIT_KIB / sum(rate + 1024 for rate in rates)
            return sum(UNIT_KIB / rate for rate in rates) / len(rates)

        yield test, sample


s.for_levels(suite, rows)
