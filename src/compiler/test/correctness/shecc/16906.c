// expect: 0
typedef int *ip;
int a = 1, b = 2, c = 3, d = 4;
#define STEP(p) ((char *) ((p) + 1) - (char *) (p))
int main(void) {
    typedef int (*T)[3];
    typedef int *(*U)[3];
    int *rows[3] = {&a, &b, &c};
    ip irows[3] = {&c, &d, 0};
    ip (*tp)[3] = &irows;
    int m[2][3] = {{1, 2, 0}, {3, 4, 0}};
    T t = &m[1], *tt = &t;
    U u = &rows, *uu = &u;
    if (*(*tp)[1] != 4 || STEP(tp) != sizeof irows || STEP(&irows) != sizeof irows ||
        *(*&irows)[0] != 3)
        return 1;
    if ((*t)[1] != 4 || STEP(t) != sizeof m[1] || STEP(tt) != sizeof(T))
        return 2;
    if (*(*u)[2] != 3 || STEP(u) != sizeof rows || STEP(uu) != sizeof(U))
        return 3;
    tt++;
    uu += 1;
    return tt - &t != 1 || uu - 1 != &u;
}
