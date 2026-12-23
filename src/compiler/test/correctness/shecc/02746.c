// expect: 10
volatile long long vw;
int f1(volatile int x) { x; x; return x; }
int f2(volatile int x) { x = x + 1; return x; }
int f3(void) { volatile int lv = 4; lv = lv + 1; return lv; }
int f4(volatile long long y) { y; y = y + 0x100000000LL; return (int) (y >> 32); }
int main(void)
{
    vw = 0x200000001LL;
    return f1(1) + f2(2) + f3() + f4(0x100000003LL) - (int) (vw >> 32) + 1;
}
