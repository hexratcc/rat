// expect: 0
struct inner { char c; long long w; short s; };
struct rec {
    int pad; char c; short s; int i; long long m; int *p;
    struct inner in; int arr[3];
};
struct point { int x; int m; };
struct holder { struct point *slots[2]; int *ip; };
struct point *identity(struct point *p) { return p; }
int main(void) {
    int x = 7;
    struct rec v, rows[2], *q = &v, *rp = rows, **rpp = &rp;
    struct inner t;
    struct point pts[2], *pp = pts, **ppp = &pp;
    struct holder h;

    v.pad = 1; v.c = 2; v.s = 3; v.i = 4; v.m = 0x100000005LL; v.p = &x;
    v.in.c = 6; v.in.w = 0x200000007LL; v.in.s = -3;
    v.arr[0] = 8; v.arr[1] = 9; v.arr[2] = 10;
    rows[1] = v;
    if (rows[1].m != 0x100000005LL || rows[1].in.w != 0x200000007LL) return 1;
    if ((*q).c != 2 || (*q).s != 3 || (*q).i != 4) return 2;
    if ((*q).m != 0x100000005LL || (*q).m != q->m) return 3;
    if (*(*q).p != 7 || (*q).in.c != 6 || (*q).in.s != -3) return 4;
    if ((*q).in.w != 0x200000007LL || (*q).arr[2] != 10) return 5;
    if ((*rpp)[1].m != 0x100000005LL || (rp)[1].in.w != 0x200000007LL) return 6;
    if ((*rpp)[1].arr[1] != 9 || (rp + 1)->i != 4) return 7;

    (*q).c = 12; (*q).s = 13; (*q).i = 14; (*q).m = 0x300000015LL;
    (*q).in.w = 0x400000017LL; (*q).arr[1] = 19; (*q).in.s = 21;
    if (v.c != 12 || v.s != 13 || v.i != 14 || v.m != 0x300000015LL) return 8;
    if (v.in.w != 0x400000017LL || v.arr[1] != 19 || v.in.s != 21) return 9;
    (*rpp)[1].m = 0x500000001LL;
    (*rpp)[1].in.w = 0x600000001LL;
    if (rows[1].m != 0x500000001LL || rows[1].in.w != 0x600000001LL) return 10;

    (*q).c += 1; (*q).s -= 1; (*q).i *= 2; (*q).m += 0x100000000LL;
    (*q).in.w -= 1; (*q).arr[1] <<= 1; (*q).p += 1;
    if (v.c != 13 || v.s != 12 || v.i != 28 || v.m != 0x400000015LL) return 11;
    if (v.in.w != 0x400000016LL || v.arr[1] != 38 || v.p != &x + 1) return 12;
    (*rpp)[1].m |= 2;
    if (rows[1].m != 0x500000003LL) return 13;

    t = (*q).in;
    if (t.w != 0x400000016LL) return 14;
    t.w = 1;
    (*q).in = t;
    if (v.in.w != 1) return 15;
    q->in.w = 2;
    t = q->in;
    rows[0].in = t;
    *rp = v;
    if (t.w != 2 || rows[0].in.w != 2 || rp->m != v.m) return 16;

    pts[1].x = 5;
    pts[1].m = 6;
    h.slots[1] = &pts[1];
    h.ip = &x;
    if ((h.slots[1])->x != 5 || (pts[1]).m != 6) return 17;
    if ((identity(&pts[1]))->x != 5 || (pp + 1)->x != 5) return 18;
    if ((*ppp)->x != pts[0].x || (h.ip)[0] != 7 || (v.arr)[2] != 10) return 19;
    (h.slots[1])->x = 15;
    (pp + 1)->m += 4;
    (*ppp)[1].x++;
    return pts[1].x != 16 || pts[1].m != 10 ? 20 : 0;
}
