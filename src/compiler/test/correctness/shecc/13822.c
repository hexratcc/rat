// expect: 12
struct S { int a; };
struct S s = { 5 };
union U { int a; char c; };
union U u = { 7 };
enum E { E1 = 1, E2 };
enum E ge = E2;
int main(void)
{
    extern struct S s;
    register struct S r;
    register union U ru = u;
    extern union U u, *up;
    register enum E re = E1;
    extern enum E ge;
    r.a = s.a + ru.a - re - ge + 3;
    return r.a;
}
union U *up = &u;
