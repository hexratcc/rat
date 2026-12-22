// expect: 7
volatile long long wide;
void f(void)
{
    wide = 0x500000006LL;
    wide = 0x100000002LL;
    wide = 0x300000004LL;
}
int main(void)
{
    f();
    return (int) (wide >> 32) + (int) wide;
}
