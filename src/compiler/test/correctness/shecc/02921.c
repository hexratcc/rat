// expect: 36
volatile int vg;
volatile int *vp;
struct S { int a; int b; };
volatile struct S vs;
volatile struct S *vsp;
volatile char varr[4];
int f1(void) { vg; return 1; }
int f2(void) { vg; vg; return 2; }
int f3(void) { volatile int lv = 3; lv; lv; return lv; }
int f4(int c) { int x = 0; if (c) x = vg; return x + 4; }
int f5(void) { vsp->b; varr[1]; (void) vg; return (vg, 5); }
int f6(void) { for (vg; vg; vg) break; return 6; }
int main(void)
{
    static volatile int backing[2];
    vp = &backing[1];
    vsp = &vs;
    *vp;
    vg = 7;
    vs.a = 1;
    return f1() + f2() + f3() + f4(1) + f5() + f6() + vs.a + vg;
}
