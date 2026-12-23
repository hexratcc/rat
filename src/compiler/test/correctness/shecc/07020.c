// expect: 61
typedef int **GPP;
typedef int *GP;
struct T { GP p; GPP gp; };
int main(void) {
    int ia[3] = {10, 20, 30};
    int *ip = ia;
    typedef int **PP;
    typedef int *IP;
    PP pp = &ip;
    GPP gp = &ip;
    IP rows[2] = {ia, ia + 1};
    struct T t;
    struct T *tp = &t;
    t.p = ia;
    t.gp = &ip;
    /* 20 + 10 + 10 + 1 + 20 = 61 */
    return pp[0][1] + *gp[0] + (rows[1][1] - rows[0][1]) +
           (t.gp[0][2] == 30) + tp->p[1];
}
