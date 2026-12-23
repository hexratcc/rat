// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } typedef int (*fn_t)(int); typedef fn_t (*rows_t)[2]; fn_t fa[2] = {inc, dec}; int main(void) { rows_t r = &fa; (*r)[0] = dec; return fa[0](1); }
