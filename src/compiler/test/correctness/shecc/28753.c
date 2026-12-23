// expect: 0
static int g[2] = {5, 6};
int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
struct refs { int *p; int *q; char *n; };
struct refs g_s = {g, g + 1, "gs"};
int *g_a[] = {g + 1, m[1]};
int main(void)
{
    static int ls[3] = {7, 8, 9};
    static int *a[] = {g, g + 1, ls, ls + 2};
    static int *rows[] = {m[0], m[1] + 1};
    static char *names[] = {"a", "b" "c"};
    static struct refs s = {g + 1, ls, "nm"};
    static struct refs sa[2] = {{g, 0, "x"}, {ls + 1, g, "y"}};
    struct refs ds = {g, ls + 1, "z"};
    if (sizeof a != 4 * sizeof(int *) || sizeof names != 2 * sizeof(char *))
        return 1;
    if (*a[0] != 5 || *a[1] != 6 || *a[2] != 7 || *a[3] != 9)
        return 2;
    if (rows[0][2] != 3 || *rows[1] != 5 || names[1][1] != 'c')
        return 3;
    if (*s.p != 6 || *s.q != 7 || s.n[1] != 'm')
        return 4;
    if (*sa[1].p != 8 || sa[1].q != g || sa[0].n[0] != 'x' || *ds.q != 8)
        return 5;
    if (g_s.p != g || *g_s.q != 6 || g_s.n[1] != 's' || *g_a[0] != 6 ||
        g_a[1][2] != 6)
        return 6;
    return 0;
}
