// expect: 16
struct S { int a; };
struct S static gs = { 2 };
int typedef T;
T const static k = 1;
long extern y;
long y = 1;
int static f(void) { return 3; }
int g(int register a, const register int b) { return a + b; }
int main(void) {
    T typedef U;
    U u = 1;
    struct S register rs = gs;
    long unsigned static int q = 4;
    long extern int y;
    for (int register i = 0; i < 1; i++)
        u += i;
    struct Q { int b; } static r = {5};
    return u + k + f() + rs.a + q + r.b + g(1, -1) - y + 1;
}
