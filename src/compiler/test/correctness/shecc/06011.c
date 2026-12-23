// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
typedef int (*fn_t)(int);
typedef fn_t arr_t[2];
typedef arr_t *rows_t;
fn_t fa[2] = {inc, dec};
arr_t *gq = &fa;
int main(void)
{
    arr_t *q = &fa;
    rows_t r = &fa;
    int a = (*q)[1](5);
    int b = (*gq)[1](5);
    int c = q[0][0](1);
    int d = r[0][0](1);
    int e = (*r)[0](1);
    return a + b + c + d + e - 14;
}
