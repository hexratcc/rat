## rat compiler suite [![test (ubuntu-latest)](https://github.com/hexratcc/rat/actions/workflows/test_ubuntu_latest.yml/badge.svg)](https://github.com/hexratcc/rat/actions/workflows/test_ubuntu_latest.yml)

rat is a simple, [**handmade**](https://handmade.network/manifesto), and *relatively* minimal compiler suite (including a [**C99 frontend**](./src/compiler/), a simple [**linker**](./src/linker/), and a [**Sea of Nodes**](https://en.wikipedia.org/wiki/Sea_of_nodes) [**backend**](./src/backend/)). Details:

- [**Optimization passes**](./src/backend/pass/README.md)
- [**Documentation**](./src/backend/README.md)
- [**VS Code extension**](https://marketplace.visualstudio.com/items?itemName=hexratcc.rat-syntax-highlighting)

### features
- **fast compiles:** `ratcc -O1` compiles `sqlite3.c` 23x faster than `clang -O1`
- **fast code:** within 10% of `gcc -O1` and 25% of `clang -O1` in `make bench`
- **debuggable:** DWARF 5, tested with gdb at `-O0` and `-O1`
- **drop-in:** gcc-style driver, builds sqlite, zlib, lz4 and wren
- **small:** rat is small, readable and easy to hack on

### running
```shell
$ make
$ make test
$ make bench
```
