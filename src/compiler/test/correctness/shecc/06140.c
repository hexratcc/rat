// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
typedef int (*fn_t)(int);
typedef fn_t garr_t[2];
int main(void)
{
    typedef fn_t arr_t[2];
    typedef arr_t *rows_t;
    typedef garr_t *grows_t;
    fn_t fa[2] = {inc, dec};
    rows_t r = &fa;
    grows_t g = &fa;
    r[0][0] = dec;
    return (*r)[1](5) - 4 + r[0][1](5) - 4 + (*g)[0](1) + g[0][1](3) - 2 +
           (sizeof(*r) != 2 * sizeof(fn_t));
}
