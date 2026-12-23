// expect: 14
typedef struct { int a; int b; } *AP, A;
typedef union { int i; char c[8]; } *UP, U;
typedef struct later *LP, L;
struct later { int w; int z; };
int main(void) {
    A a = {1, 2};
    AP ap = &a;
    U u;
    UP up = &u;
    L l;
    LP lp = &l;
    lp->z = 3;
    up->i = 4;
    /* 2 + 4 + 3 + 1 + 1 + 1 + 2 */
    return ap->b + u.i + l.z + (sizeof(A) == 8) +
           (sizeof(U) == 8) + (sizeof(L) == 8) + ap[0].a * 2;
}
