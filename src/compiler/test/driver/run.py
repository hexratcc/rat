#!/usr/bin/env python3
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lib

s = lib.Suite("driver")
if s.bench_mode:
    sys.exit(0)  # no benchmarks here
here = s.here.resolve()
check = s.check
UNSUPPORTED = ("-fPIC", "-fpic", "-fPIE", "-shared", "-S", "-static", "-m32", "-fshort-enums")


def cc(*args, cwd=None):
    cmd = [str(s.ratcc.resolve()), f"-{s.level}", *map(str, args)]
    result = subprocess.run(cmd, cwd=cwd or s.dir, capture_output=True, text=True)
    s.log(f"$ {' '.join(cmd)}\n{result.stdout}{result.stderr}")
    return result


def ran(exe, *args):
    return subprocess.run([str(exe), *args], capture_output=True, text=True)


def multi_input():
    built = cc(here / "main.c", here / "helper.c", "-Wl,-rpath", "-L", "/opt/ratcc-lib", "-Wl,/opt/ratcc-rpath", "-o", "prog")
    result = ran(s.dir / "prog") if built.returncode == 0 else None
    check("multi-input", result and result.returncode == 7 and result.stdout == "sum 42\n", "a.c b.c -o p did not run")
    check("wl-split", result and b"/opt/ratcc-rpath" in (s.dir / "prog").read_bytes(), "-Wl,-rpath -Wl,dir did not link")


def compile_only():
    built = cc("-c", here / "main.c", here / "helper.c")
    named = (s.dir / "main.o").is_file() and (s.dir / "helper.o").is_file()
    check("c-naming", built.returncode == 0 and named, "-c did not write main.o and helper.o in the cwd")
    built = cc("-c", "-o", "x.o", here / "main.c", here / "helper.c")
    check("c-o-multi", built.returncode != 0 and "cannot specify -o with -c" in built.stderr, "-c -o with 2 inputs was accepted")
    built = cc(here / "main.c", "helper.o", "-o", "mixed")
    result = ran(s.dir / "mixed") if built.returncode == 0 else None
    check("mixed-inputs", result and result.returncode == 7, ".c with .o input did not link")


def read(path):
    return path.read_text() if path.is_file() else ""


def dep_files():
    out = s.dir.resolve()
    built = cc("-c", "-MMD", "-MP", "-MF", out / "deps.dep", "-MT", "tgt", "deps.c", "-o", out / "deps.o", cwd=here)
    text = read(out / "deps.dep") if built.returncode == 0 else ""
    expected = "tgt: deps.c \\\n config.h \\\n inc/other.h\n\nconfig.h:\n\ninc/other.h:\n"
    check("mmd-mp-mf-mt", text == expected, f"deps.dep is {text!r}")
    cc("-c", "-MD", here / "main.c")
    text = read(out / "main.d")
    check("md-default-name", text.startswith("main.o: ") and "stdio.h" in text, f"main.d is {text!r}")


def hard_errors():
    for flag in UNSUPPORTED:
        built = cc(flag, "-c", here / "helper.c")
        check(f"reject{flag}", built.returncode != 0 and "unsupported option" in built.stderr, f"{flag} was not rejected")


def accepted_flags():
    built = cc("-O3", "-Wall", "-std=gnu11", "-c", here / "helper.c", "-o", "o3.o")
    check("o3-accepted", built.returncode == 0, "-O3 -Wall -std=gnu11 failed")


def preprocess_output():
    built = cc("-E", "-o", "pp.i", here / "deps.c")
    text = read(s.dir / "pp.i")
    check("e-output", built.returncode == 0 and not built.stdout and "int value" in text, "-E -o did not write pp.i")
    check("e-linemarkers", "config.h\"\n" in text and "other.h\"\n" in text, f"pp.i has no header linemarkers {text!r}")


def interposed_atexit():
    subprocess.run([s.hostcc, "-shared", "-fPIC", "-fno-builtin", here / "interpose_lib.c", "-o", "libinterpose.so"], cwd=s.dir)
    built = cc(here / "interpose.c", "libinterpose.so", f"-Wl,-rpath,{s.dir.resolve()}", "-o", "interpose")
    result = ran(s.dir / "interpose") if built.returncode == 0 else None
    check("interposed-atexit", result and result.returncode == 55, "libc_nonshared.a replaced atexit of a shared library")


def predef_override():
    built = cc("-E", "-U__x86_64__", "-D__GNUC__=9", here / "predef.c")
    good = built.returncode == 0 and "gnuc 9" in built.stdout and "x86_64\n" not in built.stdout
    check("u-d-predefined", good, f"-U and -D did not replace predefined macros {built.stdout!r}")


REJECTED = (
    ("header_error", "header_error.h:2:10:"),
    ("vla_goto", "jump into scope"),
    ("vla_switch", "switch jumps into scope"),
    ("alignas_max", "alignment exceeds the maximum"),
    ("int128", "__int128 is not supported"),
    ("mode_ti", "unsupported mode 'TI'"),
    ("complex_int", "_Complex of an integer type is not supported"),
    ("thread_local", "_Thread_local is not supported"),
    ("typedef_param", "storage class specified for a parameter"),
    ("static_member", "storage class specified for a member"),
    ("typedef_sizeof", "storage class specified for a type name"),
)


def rejected():
    for name, message in REJECTED:
        built = cc("-c", here / f"{name}.c", "-o", f"{name}.o")
        check(name.replace("_", "-"), built.returncode == 1 and message in built.stderr, f"no '{message}' error")


# the host linker rejects a second external definition, bin/link does not
def inline_definition():
    cc("-c", here / "inline_def.c", here / "inline_ext.c")
    linked = subprocess.run([s.hostcc, "-no-pie", "inline_def.o", "inline_ext.o", "-o", "inline"], cwd=s.dir, capture_output=True, text=True)
    s.log(linked.stdout + linked.stderr)
    result = ran(s.dir / "inline") if linked.returncode == 0 else None
    check("inline-definition", result and result.returncode == 0, "inline functions do not link as C99 and gnu_inline say")


def suite():
    multi_input()
    compile_only()
    dep_files()
    hard_errors()
    accepted_flags()
    preprocess_output()
    interposed_atexit()
    predef_override()
    rejected()
    inline_definition()


s.for_levels(suite)
