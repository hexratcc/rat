// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
typedef int (*const cfn_t)(int);
typedef cfn_t (*crows_t)[2];
const cfn_t cfa[2] = {inc, dec};
int main(void)
{
    crows_t c = &cfa;
    return (*c)[1](3) - 2 + c[0][0](1) - 2;
}
