// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
typedef int (*fn_t)(int);
typedef fn_t arr_t[2];
typedef arr_t *rows_t;
fn_t fa[2] = {inc, dec};
rows_t g = &fa;
int main(void)
{
    rows_t r = &fa;
    arr_t *q = &fa;
    (*r)[0] = dec;
    int v = fa[0](1);
    (*r)[0] = inc;
    return (*r)[0](1) - 2 + (*g)[1](1) + r[0][1](3) - 2 + (*q)[1](5) - 4 + v +
           (sizeof(*r) != 2 * sizeof(fn_t)) + (**q)(7) - 8;
}
