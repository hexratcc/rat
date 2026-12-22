// expect: 0
int global_rows[3][2] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
int global_planes[2][2][3] = { { { 1, 2, 3 }, { 4, 5, 6 } },
                               { { 7, 8, 9 }, { 10, 11, 12 } } };
int second(int *row) { return row[1]; }
int main(void) {
    int v[2][2] = { { 1, 2 }, { 3, 0 } };
    int *p;
    p = v[1];
    int *q = v[0];
    int *g = global_rows[2];
    int *r = global_planes[1][0];
    int (*plane)[3] = global_planes[1];
    int (*next)[3];
    next = global_planes[0] + 1;
    int i = 1;
    return p[0] != 3 || q[1] != 2 || g[0] != 5 || r[2] != 9 ||
           plane[1][1] != 11 || next[0][2] != 6 || second(v[1]) != 0 ||
           *(v[1] + 1) != 0 || *v[0] != 1 || *(global_rows[i] + 1) != 4 ||
           v[1] - v[0] != 2 || global_rows[2] - global_rows[0] != 4 ||
           sizeof(v[1]) != 2 * sizeof(int) || !v[1] ||
           sizeof(*global_planes[1]) != 3 * sizeof(int);
}
