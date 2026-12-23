# SciMark 2.0 (vendored)

- Upstream: https://math.nist.gov/scimark2/scimark2_1c.zip, sha256 `223464cd7e90b4c22e2af08dbae6f6faa33e65b01e1c58e5a176837bc67958be`, unpacked unchanged in `scimark2/`.
- License: public domain, by Roldan Pozo and Bruce Miller (NIST), see https://math.nist.gov/scimark2/credits.html.
- `driver.c` is ours. It runs a fixed number of cycles and prints a checksum, so `scimark2.c` and `kernel.c` are not built.
