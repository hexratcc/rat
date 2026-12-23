// expect: 41
struct S { int a; };
typedef int T;
typedef char *str_t;
int outer(void) { int twice(int); return twice(3); }
int main(void)
{
    int f = 1;
    struct S make(int);
    char *text(void);
    T add(int), value = 3;
    str_t name(void);
    unsigned count(void), *slot(void);
    int x = 2, *ptr(void), y = 4;
    struct S v = {1}, other(void);
    {
        int f(void);
        if (f() != 7)
            return 1;
    }
    struct S m = make(5);
    struct S o = other();
    char *t = text();
    unsigned *k = slot();
    str_t n = name();
    int *p = ptr();
    return m.a + o.a + *t + add(1) + value + count() + *k + n[0] + x + *p + y +
           v.a + f + outer();
}
int f(void) { return 7; }
int twice(int v) { return v * 2; }
struct S make(int v) { struct S s; s.a = v; return s; }
struct S other(void) { struct S s; s.a = 2; return s; }
char *text(void) { return "\001"; }
T add(int v) { return v; }
str_t name(void) { return "\002"; }
unsigned count(void) { return 2; }
unsigned *slot(void) { static unsigned k = 7; return &k; }
int *ptr(void) { static int k = 4; return &k; }
