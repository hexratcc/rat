// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
typedef int (*fn_t)(int);
fn_t fa[2] = {inc, dec};
int main(void)
{
    typedef fn_t (*rows_t)[2];
    typedef int (*(*spelled_t)[2])(int);
    rows_t r = &fa;
    spelled_t s = &fa;
    (*r)[0] = dec;
    int v = fa[0](1);
    r[0][0] = inc;
    return v + (*r)[0](1) - 2 + (*s)[1](3) - 2 + r[0][1](5) - 4 + s[0][0](0) - 1 +
           (sizeof(*r) != 2 * sizeof(fn_t)) + (sizeof(rows_t) != sizeof(void *));
}
