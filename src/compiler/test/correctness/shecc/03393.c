// expect: 0
struct holder { int (*row)[3]; };
int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
int (*gpas[2])[3] = {m, m + 1};
int main(void)
{
    int (*pas[2])[3] = {m, m + 1};
    int (**pr)[3] = pas;
    int (**q)[3] = pas + 1;
    struct holder h = {m + 1}, *hp = &h;
    int *e = *pas[1];
    if ((*pas[0])[2] != 3 || (*pas[1])[0] != 4 || pas[1][0][1] != 5) return 1;
    if ((*gpas[1])[2] != 6 || (*hp->row)[1] != 5 || (*h.row)[0] != 4) return 2;
    (*pas[1])[2] = 9;
    if (m[1][2] != 9 || sizeof(*pas[0]) != 3 * sizeof(int)) return 3;
    if ((*pr[1])[1] != 5 || (**pr)[2] != 3 || e[2] != 9) return 4;
    if ((**(pas + 1))[1] != 5 || (**q)[0] != 4 || q - pas != 1) return 5;
    if ((**(pr + 1))[2] != 9 || *(*pas[0] + 1) != 2) return 6;
    return 0;
}
