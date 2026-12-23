// expect: 0
struct S { int a, b, c, d; };
union U { int i; char c[8]; };
struct S make(int x) { struct S s = {x, x + 1, x + 2, x + 3}; return s; }
union U make_u(int x) { union U u; u.i = x; return u; }
struct S (*get(void))(int) { return make; }
union U (*get_u(void))(int) { return make_u; }
struct S (*(*pg)(void))(int) = get;
struct S apply(struct S (*f)(int), int v) { return f(v); }
int main(void)
{
    struct S (*cb)(int) = get();
    struct S r1 = get()(10);
    struct S r2 = pg()(20);
    struct S r3 = apply(get(), 30);
    union U u = get_u()(7);
    return r1.a != 10 || r1.d != 13 || r2.c != 22 || r3.b != 31 ||
           cb(1).d != 4 || u.i != 7;
}
