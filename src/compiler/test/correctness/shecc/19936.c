// expect: 0
int inc(int x) { return x + 1; }
int a(void) { return 7; }
struct ops { int (*f)(int); int (*g)(void); };
struct ops o = { (int (*)(int)) inc, (int (*)(void)) a };
int (*t[2])(void) = { (int (*)(void)) a, 0 };
int main(void)
{
    struct ops lo = { (int (*)(int)) inc, (int (*)(void)) 0 };
    int (*lt[2])(void) = { (int (*)(void)) a, 0 };
    return o.f(1) != 2 || o.g() != 7 || t[0]() != 7 || t[1] != 0 || lo.f(2) != 3 || lo.g != 0 || lt[0]() != 7;
}
