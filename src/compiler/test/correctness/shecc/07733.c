// expect: 21
struct file_later *file_ptr;
struct file_later { int v; };
int owner(void) { struct foreign_ptr { int a, b; } x; x.a = 1; x.b = 2; return x.a + x.b; }
int user(void) { struct foreign_ptr *p = 0; return p == 0; }
int members(void) {
    struct inner { int x; };
    struct outer { struct inner in; struct unseen *link; int y; } o;
    o.in.x = 3;
    o.link = 0;
    o.y = 4;
    return o.in.x + o.y;
}
int late(void) {
    struct late_tag *lp;
    struct late_tag { int q; } l;
    l.q = 6;
    lp = &l;
    return lp->q;
}
int main(void) {
    struct file_later f;
    f.v = 7;
    file_ptr = &f;
    return owner() + user() + members() + late() + file_ptr->v - 3;
}
