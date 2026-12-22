// expect: 44
struct big { char a[65536]; int m; struct { int x; int y; } in; };
struct big store;
int get_m(struct big *q) { return (*q).m; }
int get_a(struct big *q) { return (*q).a[3]; }
int *addr_m(struct big *q) { return &(*q).m; }
int main(void) {
    struct big *q = &store;
    store.a[3] = 5;
    store.m = 10;
    (*q).m++;
    ++(*q).in.y;
    (*q).in.x = 2;
    *addr_m(q) += 1;
    (void) *q;
    *q;
    return get_m(q) + get_a(q) + (*q).in.x + (*q).in.y + ((*q).in).x * 10 +
           (*(q + 0)).a[3] - 1;
}
