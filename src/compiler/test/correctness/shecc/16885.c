// expect: 0
typedef int row[3];
struct P { int x, y; };
int f(int a[4]) { return sizeof a == sizeof(int *) && sizeof(a) == sizeof(int *) && sizeof a[0] == sizeof(int) && sizeof *a == sizeof(int); }
int g(char b[]) { return sizeof(b) == sizeof(char *); }
int h(int m[3][4]) { return sizeof m == sizeof(int *) && sizeof(m[0]) == 4 * sizeof(int) && sizeof *m == 4 * sizeof(int) && sizeof m[1][2] == sizeof(int); }
int k(row r) { return sizeof r == sizeof(int *) && sizeof(r[1]) == sizeof(int); }
int l(struct P ps[2], char *names[5]) { return sizeof(ps) == sizeof(void *) && sizeof ps[0] == sizeof(struct P) && sizeof names == sizeof(char **) && sizeof(names[0]) == sizeof(char *); }
int n(int u[][4]) { return sizeof u == sizeof(int *) && sizeof u[0] == 4 * sizeof(int); }
int main(void) {
    int x[4], y[3][4], z[3];
    struct P ps[2];
    char *names[5];
    { int a[7]; if (sizeof a != 7 * sizeof(int)) return 9; }
    return !f(x) + !g(0) * 2 + !h(y) * 4 + !k(z) * 8 + !l(ps, names) * 16 + !n(y) * 32;
}
