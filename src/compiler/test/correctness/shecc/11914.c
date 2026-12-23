// expect: 0
typedef int row[2];
typedef row plane[2];
struct rows { char tag; row r[3]; };
row g_m[2] = {{1, 2}, {3, 4}};
row g_t[] = {{1, 2}, {3, 4}, {5, 6}};
row g_e[2] = {1, 2, 3, 4};
plane g_c[2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
struct rows g_r = {9, {{1, 2}, {3, 4}, {5, 6}}};
row *g_pr = &g_m[1];
row g_a, g_b;
int sum_rows(row r[], int n)
{
    int s = 0;
    for (int i = 0; i < n; i++)
        s += r[i][0] * 10 + r[i][1];
    return s;
}
int last(row r[3]) { return r[2][1]; }
int cube_at(plane p[], int i, int j, int k) { return p[i][j][k]; }
#define SIZES(m, t, c, b) (sizeof m * 1000000 + sizeof t * 10000 + \
                          sizeof c * 100 + sizeof b)
int check(row *m, row *t, row *e, plane *c, struct rows *r, row *pr, int sizes)
{
    if (sizes != 16243208)
        return 1;
    if ((char *) &m[1][1] - (char *) m != 12)
        return 2;
    if (m[1][0] != 3 || t[2][1] != 6 || e[1][1] != 4 || e[0][1] != 2)
        return 3;
    if ((char *) &c[1][1][1] - (char *) c != 28 || c[1][0][1] != 6)
        return 4;
    if (sizeof(struct rows) != 28 || r->r[2][1] != 6 ||
        (char *) &r->r[1][0] - (char *) r != 12)
        return 5;
    if ((char *) pr - (char *) m != 8 || (*pr)[1] != 4 || pr[0][0] != 3)
        return 6;
    if (sum_rows(t, 3) != 102 || last(t) != 6 || cube_at(c, 1, 1, 1) != 8)
        return 7;
    return 0;
}
int block(void)
{
    row m[2] = {{1, 2}, {3, 4}};
    row t[] = {{1, 2}, {3, 4}, {5, 6}};
    row e[2] = {1, 2, 3, 4};
    plane c[2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
    struct rows r = {9, {{1, 2}, {3, 4}, {5, 6}}};
    row *pr = &m[1];
    row a, b;
    b[1] = 7;
    a[1] = 8;
    c[0][1][1] = 41;
    if (b[1] != 7 || c[0][1][1] != 41 || c[1][0][0] != 5)
        return 8;
    c[0][1][1] = 4;
    return check(m, t, e, c, &r, pr, SIZES(m, t, c, b));
}
int block_static(void)
{
    static row m[2] = {{1, 2}, {3, 4}};
    static row t[] = {{1, 2}, {3, 4}, {5, 6}};
    static row e[2] = {1, 2, 3, 4};
    static plane c[2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
    static struct rows r = {9, {{1, 2}, {3, 4}, {5, 6}}};
    static row *pr = &m[1];
    static row a, b;
    return check(m, t, e, c, &r, pr, SIZES(m, t, c, b));
}
int main(void)
{
    int rc = check(g_m, g_t, g_e, g_c, &g_r, g_pr, SIZES(g_m, g_t, g_c, g_b));
    if (rc)
        return rc;
    rc = block();
    if (rc)
        return rc + 10;
    rc = block_static();
    return rc ? rc + 20 : 0;
}
