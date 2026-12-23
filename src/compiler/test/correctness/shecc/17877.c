// expect: 0
enum { ce_k = 3 };
int ce_g[4];
int ce_m[2][3];
int ce_v;
char *ce_cp;
int *ce_pa[3];
int (*ce_pp)[6];
int ce_sizes[] = {
    sizeof(((ce_g))[0]), sizeof((ce_m[1])[2]), sizeof((ce_v) + 1),
    sizeof(((ce_g)) + 1), sizeof(((ce_k))), sizeof(ce_k + 1), sizeof(ce_cp[1]),
    sizeof(ce_pa[1]), sizeof((*ce_pa[1])), sizeof((*ce_pp)), sizeof((*ce_pp)[1]),
};
enum { ce_row = sizeof((ce_m[1])[2]), ce_slot = sizeof(ce_pa[1]) };
int main(void) {
    char bound[sizeof((*ce_pp))];
    static int local = sizeof(((ce_m))[1]);
    int expected[] = {
        sizeof(((ce_g))[0]), sizeof((ce_m[1])[2]), sizeof((ce_v) + 1),
        sizeof(((ce_g)) + 1), sizeof(((ce_k))), sizeof(ce_k + 1), sizeof(ce_cp[1]),
        sizeof(ce_pa[1]), sizeof((*ce_pa[1])), sizeof((*ce_pp)), sizeof((*ce_pp)[1]),
    };
    for (int i = 0; i < 11; i++)
        if (ce_sizes[i] != expected[i])
            return i + 1;
    return ce_row != sizeof(int) || ce_slot != sizeof(int *) ||
           sizeof(bound) != 6 * sizeof(int) || local != 3 * sizeof(int) ||
           expected[7] != sizeof(int *) || expected[9] != 6 * sizeof(int);
}
