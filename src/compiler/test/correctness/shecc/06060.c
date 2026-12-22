// expect: 0
int inc(int x) { return x + 1; }
typedef int (*fn_t)(int);
typedef const fn_t (*crows_t)[2];
const fn_t fa[2] = {inc, inc};
int main(void) { crows_t c = &fa; return (*c)[1](5) - 6 + c[0][0](1) - 2; }
