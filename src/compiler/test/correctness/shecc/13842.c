// expect: 4
struct S { int a; };
struct S make(int v) { struct S s; s.a = v; return s; }
int main(void)
{
    const struct S cs = { 3 }, *cp = &cs;
    static struct S ss = { 4 }, *sp = &ss;
    struct S a = make(5), b = a, arr[2] = { { 1 }, { 2 } };
    volatile enum { V1 = 2 } ve = V1, *vp = &ve;
    struct { struct S inner; int k; } nest = { { 8 }, 9 }, *np = &nest;
    union { int i; char c; } un = { 0 };
    static struct { int z; } st = { 1 };
    sp->a++;
    np->k += st.z;
    return cp->a + ss.a + a.a + b.a + arr[1].a + *vp + nest.inner.a + nest.k +
           un.i - 36 + sizeof(nest) / sizeof(int) - 2;
}
