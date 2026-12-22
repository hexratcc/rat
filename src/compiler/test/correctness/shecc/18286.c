// expect: 0
struct rows { int m[2][2]; int k; };
union urows { int m[2][3]; char c; };
struct flat { int a[4]; int b; };
struct rows g1 = { .m = { [1] = {3, 4}, [0] = {1, 2} } };
struct rows g2 = { .m = { [1][0] = 3, 4 }, 9 };
union urows g3 = { .m = { [1] = {4, 5}, [0] = {1} } };
struct flat g4 = { .a = { [2] = 5, [0] = 1, 2 }, 7 };
int check(struct rows *r1, struct rows *r2, union urows *u, struct flat *f) {
    int r = 0;
    if (r1->m[0][0] != 1 || r1->m[0][1] != 2 || r1->m[1][0] != 3 ||
        r1->m[1][1] != 4)
        r |= 1;
    if (r2->m[0][0] || r2->m[0][1] || r2->m[1][0] != 3 || r2->m[1][1] != 4 ||
        r2->k != 9)
        r |= 2;
    if (u->m[0][0] != 1 || u->m[0][1] || u->m[0][2] || u->m[1][0] != 4 ||
        u->m[1][1] != 5 || u->m[1][2])
        r |= 4;
    if (f->a[0] != 1 || f->a[1] != 2 || f->a[2] != 5 || f->a[3] || f->b != 7)
        r |= 8;
    return r;
}
int main(void) {
    struct rows l1 = { .m = { [1] = {3, 4}, [0] = {1, 2} } };
    struct rows l2 = { .m = { [1][0] = 3, 4 }, 9 };
    union urows l3 = { .m = { [1] = {4, 5}, [0] = {1} } };
    struct flat l4 = { .a = { [2] = 5, [0] = 1, 2 }, 7 };
    static struct rows s1 = { .m = { [1] = {3, 4}, [0] = {1, 2} } };
    static struct rows s2 = { .m = { [1][0] = 3, 4 }, 9 };
    static union urows s3 = { .m = { [1] = {4, 5}, [0] = {1} } };
    static struct flat s4 = { .a = { [2] = 5, [0] = 1, 2 }, 7 };
    return check(&g1, &g2, &g3, &g4) | check(&l1, &l2, &l3, &l4) << 4 |
           check(&s1, &s2, &s3, &s4);
}
