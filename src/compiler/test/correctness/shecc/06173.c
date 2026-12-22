// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } int (*fa[2])(int) = {inc, dec}; int main(void) { int (*(*r)[2])(int) = &fa; return (*r)[0](1) - 2 + r[0][1](3) - 2; }
