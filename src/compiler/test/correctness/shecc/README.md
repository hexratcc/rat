# shecc tests (imported)

- Upstream: https://github.com/sysprog21/shecc, `tests/driver.sh` at commit `0f0f4f84ff529939a3617f629b61a01aec38561f`. BSD-2-Clause, see `license`.
- Each case is the heredoc of one `try_` or `try_output` call, named after the line of the call.
- Changed: a directive block at the top of each case. `\\` in an unquoted heredoc is `\`, as bash passes it on.
- Expected values: gcc 15, clang 21 and upstream agree at `-O0` and `-O2` with `-std=c11`.
- Left out: GNU extensions, other shell expansions, 32-bit results, UB the sanitizers find, implementation-defined results, copies of other cases, and programs gcc or clang reject as C11.
