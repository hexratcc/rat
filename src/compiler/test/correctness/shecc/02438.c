// expect: 0
typedef char *str;
struct T { char *n[2]; int k; } gt = {"s", "t", 4};
struct T2 { str n[2]; int k; };
struct M { str n[2][2]; int k; } gm = {"a", "b", "c", "d", 3};
struct T2 gt2 = {"u", "v", 5}, gta[2] = {"a", "b", 1, "c", "d", 2};
int main(void) {
    struct T t = {"s", "t", 4};
    static struct T2 st2 = {"y", "z", 6};
    struct T2 ta[2] = {"a", "b", 1, "c", "d", 2};
    struct M m = {"e", "f", "g", "h", 7};
    if (*gt.n[1] != 't' || gt.k != 4 || *gt2.n[1] != 'v' || gt2.k != 5 ||
        *gta[1].n[0] != 'c' || gta[1].k != 2 || *gm.n[1][0] != 'c' ||
        gm.k != 3)
        return 1;
    return *t.n[0] != 's' || t.k != 4 || *st2.n[1] != 'z' || st2.k != 6 ||
           *ta[1].n[1] != 'd' || ta[1].k != 2 || *m.n[1][1] != 'h' ||
           m.k != 7;
}
