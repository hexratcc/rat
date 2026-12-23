// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
typedef int (*const cfn_t)(int);
typedef int (*fn_t)(int);
const cfn_t cfa[2] = {inc, dec};
fn_t fa[2] = {inc, dec};
int main(void)
{
    typedef cfn_t (*crows_t)[2];
    typedef fn_t (*rows_t)[2], (*other_t)[2];
    crows_t c = &cfa;
    rows_t r = &fa;
    other_t o = r;
    o[0][0] = dec;
    return (*c)[1](3) - 2 + c[0][0](1) - 2 + fa[0](1);
}
