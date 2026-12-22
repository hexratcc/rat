// expect: 8
struct S { int a; };
union U { int a; char c; };
extern volatile struct S s;
volatile struct S s = { 3 };
extern volatile union U u;
volatile union U u, u2;
volatile struct R { int a; } r1, r2;
extern volatile struct R r2;
volatile int *p, q;
extern volatile int *p;
extern volatile int q;
int main(void) {
    s.a++;
    u.a = 4;
    r2.a = s.a;
    return r2.a + u.a;
}
