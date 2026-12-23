// expect: 0
struct S;
typedef const struct S S_const;
S_const *gp;
struct S { int a; int b; };
int read_it(S_const *p) { return p->a + p->b; }
int main(void)
{
    struct S s = {1, 2};
    gp = &s;
    return read_it(gp) != 3 || sizeof(*gp) != sizeof(struct S);
}
