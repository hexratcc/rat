// expect: 0
typedef int row[3];
struct S { int x; int arr[5]; int mm[2][3]; };
int arr[4];
int (*gp)[4] = &arr;
char *sa[3] = {"a", "b", "c"};
#define STEP(p) ((char *) ((p) + 1) - (char *) (p))
int take(int (*p)[4]) { return (*p)[3]; }
int param(int a[4]) { int **pp = &a; return *pp == a && STEP(&a) == sizeof(int *); }
int main(void) {
    static int sl[6];
    int la[4] = {1, 2, 3, 4}, m[3][2], m3[2][3][4];
    row r = {7, 8, 9};
    struct S st[2], *sp = &st[1];
    int (*q)[4] = &arr, (*pm)[2] = &m[1];
    char *(*ps)[3] = &sa;
    arr[3] = 11;
    arr[1] = 5;
    if (take(&arr) != 11 || (&arr)[0][1] != 5 || (*&arr)[1] != 5 ||
        (*gp)[3] != 11 || sizeof(*&arr) != sizeof arr)
        return 1;
    if (STEP(&arr) != sizeof arr || STEP(&sl) != sizeof sl ||
        STEP(&la) != sizeof la || (*&la)[2] != 3 || &arr + 1 <= &arr)
        return 2;
    if (STEP(&r) != sizeof r || (*&r)[2] != 9 || STEP(&m) != sizeof m ||
        STEP(&m[1]) != sizeof m[1] || STEP(&m3[1]) != sizeof m3[1] ||
        STEP(&m3[1][2]) != sizeof m3[1][2])
        return 3;
    if (STEP(&sp->arr) != sizeof sp->arr || STEP(&st[0].mm) != sizeof st[0].mm ||
        STEP(&sp->mm[1]) != sizeof sp->mm[1])
        return 4;
    if (STEP(&sa) != sizeof sa || STEP(ps) != sizeof sa || *(*&sa)[1] != 'b' ||
        *(*ps)[2] != 'c' || *(&sa)[0][2] != 'c')
        return 5;
    m[1][1] = 6;
    if ((*pm)[1] != 6 || (*&m[1])[1] != 6 || !param(la))
        return 6;
    q++;
    if (q - &arr != 1 || STEP(q - 1) != sizeof arr)
        return 7;
    q -= 1;
    return q != &arr;
}
