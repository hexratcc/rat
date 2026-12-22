// expect: 0
extern int a[];
int a[3] = {1, 2, 3};
int b[];
int guard_b = 5;
int b[4];
int c[3] = {7, 8, 9};
extern int c[];
int guard_c = 6;
extern int m[][2];
int m[3][2] = {{1, 2}, {3, 4}, {5, 6}};
int main(void) {
    for (int i = 0; i < 4; i++)
        b[i] = 11;
    return sizeof(a) != 3 * sizeof(int) || a[2] != 3 ||
           sizeof(b) != 4 * sizeof(int) || guard_b != 5 || b[3] != 11 ||
           sizeof(c) != 3 * sizeof(int) || c[2] != 9 || guard_c != 6 ||
           sizeof(m) != 6 * sizeof(int) || m[2][1] != 6;
}
