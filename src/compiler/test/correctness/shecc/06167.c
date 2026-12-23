// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } typedef int (*fn_t)(int); typedef fn_t (*rows_t)[2]; fn_t fa[2] = {inc, dec}; rows_t g = &fa; int main(void) { rows_t r = &fa; return (*r)[0](1) - 2 + (*g)[1](1) + r[0][1](3) - 2 + (sizeof(*r) != 2 * sizeof(fn_t)); }
