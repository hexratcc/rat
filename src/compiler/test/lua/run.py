#!/usr/bin/env python3
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("lua")
s.require_checkout()
lua = s.here / "lua"


def build(tests=False):
    # computed goto is a GNU extension, so every compiler gets the switch
    s.flags = [f"-I{lua}", "-DLUA_USE_JUMPTABLE=0"]
    if tests:
        s.flags.append('-DLUA_USER_H="ltests.h"')
    s.ldlibs = ["-lm"]
    s.compile(".", [src for src in lua.glob("*.c") if src.name != "onelua.c"])
    return s.link("lua", sorted(s.dir.glob("*.o")))


def suite():
    exe = build(tests=True).resolve()
    tree = s.dir / "testes"
    shutil.copytree(lua / "testes", tree)  # the tests write files into the cwd
    # _port skips the parts that need LUA_USE_POSIX
    log = s.dir / "all.log"
    with open(log, "wb") as out:
        result = s.call([exe, "-e", "_port=true _nomsg=true", "all.lua"], cwd=tree, stdout=out, stderr=subprocess.STDOUT)
    good = result.returncode == 0 and b"final OK !!!" in log.read_bytes()
    s.check("all", good, f"see {log}")


def rows():
    exe = build()
    for script in sorted((s.here / "bench").glob("*.lua")):

        def sample():
            return s.reported(r"elapsed: ([\d.]+)", [exe, script])

        yield script.stem, sample


s.for_levels(suite, rows)
