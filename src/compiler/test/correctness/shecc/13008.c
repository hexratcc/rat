// expect: 0
typedef int T;
int (g) = 3;
int (ga)[2] = {1, 2};
int *(gp) = &g;
int (a1), (b1) = 2;
struct S { int (m); char (name)[4]; };
int (f)(void) { return 1; }
int h(int (*), int (y));
int h(int *p, int y) { return *p + y; }
int main(void) {
    static int (s2) = 4;
    int (s) = 5;
    int (a)[3] = {1, 2, 3};
    T (t) = 6;
    struct S r;
    int sum = 0;
    r.m = 5;
    for (int (i) = 0; i < 3; i++)
        sum += a[i];
    return g + ga[1] + *gp + b1 + r.m + f() + h(&g, 1) + s2 + s + sum + t +
           sizeof(r.name) != 45;
}
