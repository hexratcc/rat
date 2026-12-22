// expect: 0
typedef int (*thunk_t)(void);
int inc(int x) { return x + 1; }
int a(void) { return 7; }
struct ops { int (*f)(int); int (*g)(void); thunk_t h; };
struct ops o = { .g = (int (*)(void)) a, .f = (int (*)(int)) &inc, .h = (thunk_t) a };
struct ops list[2] = { { (int (*)(int)) inc, 0, 0 }, { 0, (int (*)(void)) 0, (thunk_t) 0 } };
static int (*t[3])(void) = { (int (*)(void)) a, 0, (thunk_t) a };
int main(void)
{
    static struct ops so = { (int (*)(int)) inc };
    return o.f(1) != 2 || o.g() != 7 || o.h() != 7 || list[0].f(5) != 6 ||
           list[1].g != 0 || t[2]() != 7 || so.f(0) != 1;
}
