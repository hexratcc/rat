// expect: 0
struct rec { int x; char c; long long w; int *p; _Bool b; int m; };
struct holder { struct rec *slots[2]; };
int main(void) {
    int x = 5, arr[4] = {10, 20, 30, 40};
    int *p = &x, *ap = arr, **pp = &ap;
    char ch = 'a', *cp = &ch;
    long long wide = 0xFFFFFFFFLL, *lp = &wide;
    _Bool flag = 1, *bp = &flag;
    struct rec r = {1, 'b', 0x1FFFFFFFFLL, arr, 0, 7};
    struct rec *rp = &r, *slots[2] = {&r, &r}, **rpp = slots;
    struct holder h;
    int v;

    ++*p;
    --*p;
    (*p)++;
    (*p)--;
    if (x != 5) return 1;
    if (++*p != 6 || (*p)++ != 6 || x != 7 || --*p != 6 || (*p)-- != 6 ||
        x != 5)
        return 2;
    ++*cp;
    if (ch != 'b' || (*cp)++ != 'b' || ch != 'c') return 3;
    ++*lp;
    if (wide != 0x100000000LL || (*lp)-- != 0x100000000LL ||
        wide != 0xFFFFFFFFLL || --*lp != 0xFFFFFFFELL)
        return 4;
    ++*pp;
    (*pp)++;
    if (*ap != 30 || ap != arr + 2) return 5;
    --*pp;
    (*pp)[1]++;
    if (arr[2] != 31) return 6;
    ap = arr;
    v = ++*ap++;
    if (v != 11 || arr[0] != 11 || ap != arr + 1) return 7;
    ++*bp;
    if (flag != 1) return 8;
    (*bp)--;
    if (flag != 0) return 9;
    --*bp;
    if (flag != 1) return 10;
    ++rp->x;
    ++(*rp).m;
    (*rp).w++;
    (*rp).p++;
    if (r.x != 2 || r.m != 8 || r.w != 0x200000000LL || *r.p != 20) return 11;
    ++(*rp).b;
    (*rp).b++;
    if (r.b != 1) return 12;
    (*rpp)->x++;
    ++(*rpp)->c;
    if (r.x != 3 || r.c != 'c') return 13;
    h.slots[1] = &r;
    (h.slots[1])->m--;
    ++(h.slots[1])->m;
    (h.slots[1])->m++;
    return r.m != 9 ? 14 : 0;
}
