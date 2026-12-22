#!/usr/bin/env python3
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("sqlite")
s.require_checkout()
sqlite = s.here / "sqlite"
FLAGS = [f"-I{sqlite}", "-DSQLITE_THREADSAFE=0", "-DSQLITE_OMIT_LOAD_EXTENSION", "-DSQLITE_OS_UNIX=1", "-DSQLITE_DISABLE_INTRINSIC"]
HASH = "Verification Hash: 14539836 bb5f77b66e1b6374cc5cf3d391f580b70c685c707f6cf0cb"


def suite():
    s.flags = FLAGS
    s.ldlibs = ["-lm"]
    s.compile(".", [sqlite / "sqlite3.c", sqlite / "shell.c"])
    exe = s.link("sqlite3", [s.dir / "sqlite3.o", s.dir / "shell.o"])
    (s.dir / "test.db").unlink(missing_ok=True)
    with open(s.here / "test.sql") as sql, open(s.dir / "shell.log", "w") as log:
        result = s.call([exe, s.dir / "test.db"], stdin=sql, stdout=log, stderr=subprocess.STDOUT)
    good = result.returncode == 0 and (s.dir / "shell.log").read_bytes() == (s.here / "test.expected").read_bytes()
    s.check("shell", good, f"see {s.dir}/shell.log")


def rows():
    s.flags = FLAGS
    s.ldlibs = ["-lm"]
    s.compile(".", [sqlite / "sqlite3.c", s.here / "speedtest1.c"])
    exe = s.link("speedtest1", [s.dir / "sqlite3.o", s.dir / "speedtest1.o"])

    def sample():
        return s.reported(rf"TOTAL\.+ +([\d.]+)s\n{HASH}", [exe, "--memdb", "--verify", "--size", "60"])

    yield "speedtest1", sample


s.for_levels(suite, rows)
