// expect: 42
typedef struct { int m; int n; } S, *SP, SA[2];
typedef struct tagged { int v; } T, *TP;
typedef struct later L, *LP;
typedef union { int i; char c; } U, *UP;
typedef int I, *IP, IA[3], (*FP)(int);
typedef enum { E0, E1, E2 } E, *EP;
typedef const int *CIP;
typedef IP const CP;
struct later { int w; };
int twice(int v) { return 2 * v; }
int main(void) {
    int x = 3;
    S s[2] = {{1, 2}, {3, 4}};
    SP sp = s + 1;
    SA sa;
    T t = {5};
    TP tp = &t;
    struct tagged *raw = tp;
    L l;
    LP lp = &l;
    U u;
    UP up = &u;
    IA ia = {1, 2, 3};
    IP ip = ia;
    FP fp = twice;
    E e = E2;
    EP ep = &e;
    CIP cip = &x;
    CP cp = &x;
    lp->w = 6;
    up->i = 7;
    sa[1] = s[0];
    *cp += 1;
    /* 4 + 5 + 6 + 7 + 3 + 2 + 2 + 4 + 1 + 8 */
    return sp->n + raw->v + l.w + u.i + ip[2] + *ep + sa[1].n + *cip +
           (sizeof(sa) == 2 * sizeof(S)) + fp(4);
}
