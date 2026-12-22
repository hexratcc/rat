// expect: 0
struct h { int *ip; char **cpp; int (*row)[3]; };
int main(void)
{
    int arr[8] = {0, 1, 2, 3, 4, 5, 6, 7};
    int m[3][3];
    char *strs[4];
    int *ps[2] = {arr, arr};
    int (*pas[1])[3] = {m};
    struct h s = {arr, strs, m}, *sp = &s;
    int *p = arr;
    s.ip += 2;
    sp->cpp += 3;
    ps[1] -= -3;
    s.row += 1;
    pas[0] += 2;
    p += 5;
    p[0] += 10;
    ps[0][1] -= 1;
    if (s.ip != arr + 2 || s.cpp != strs + 3 || ps[1] != arr + 3) return 1;
    if (s.row != m + 1 || pas[0] != m + 2 || p != arr + 5) return 2;
    return arr[5] != 15 || arr[1] != 0;
}
