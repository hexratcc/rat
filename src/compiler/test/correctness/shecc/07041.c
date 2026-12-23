// expect: 11
struct S { int m; int n; };
int main(void) {
    typedef struct S *SP;
    typedef struct S **SPP;
    struct S s[2] = {{1, 2}, {3, 4}};
    SP sp = s;
    SP sps[2] = {s + 1, s};
    SPP spp = &sp;
    SPP spp2 = sps;
    /* 4 + 3 + 2 + 2 = 11 */
    return spp2[1][1].n + spp2[0]->m + spp[0]->n + sps[1]->n;
}
