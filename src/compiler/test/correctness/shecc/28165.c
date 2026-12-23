// expect: 0
int f(void), g(int);
int h(int), value = 4, *ptr, k(void);
struct S { int a; };
struct S make(int), other;
union U { int a; } umake(void), uobj;
enum E { E1 = 1 } emake(void), eobj = E1;
static int sf(int), sg(void);
int f(void) { return 1; }
int g(int x) { return x + 1; }
int h(int x) { return x * 2; }
int k(void) { return value; }
struct S make(int v) { struct S s; s.a = v; return s; }
union U umake(void) { union U u; u.a = 6; return u; }
enum E emake(void) { return E1; }
static int sf(int x) { return x - 1; }
static int sg(void) { return 3; }
int main(void)
{
    extern int y, late(void), z;
    struct S m = make(5);
    union U u = umake();
    ptr = &value;
    other.a = 2;
    return f() + g(2) + h(3) + k() + *ptr + m.a + other.a + sf(1) + sg() +
           u.a + emake() + eobj + late() + y + z - 46;
}
int y = 2, z = 3;
int late(void) { return 5; }
