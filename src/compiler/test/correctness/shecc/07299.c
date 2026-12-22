// expect: 56
struct Q { char outer[8]; };
int bump(void *p);
int main(void) {
    typedef struct { int b; } R, *RP;
    typedef struct node { struct node *next; int v; } node_t, *node_ptr;
    typedef union { int x; char c[8]; } U;
    typedef enum { AA = 5, BB } E;
    R r = {2};
    RP p = &r;
    node_t n1, n2;
    node_ptr np = &n1;
    U u;
    E e = BB;
    n1.next = &n2;
    n2.v = 9;
    p->b += 1;
    u.x = 2;
    {
        typedef struct Q { short s; } R;
        R inner;
        struct Q tagged;
        inner.s = 4;
        tagged.s = 5;
        if (sizeof(R) != 2 || sizeof(struct Q) != 2)
            return 1;
        r.b += inner.s + tagged.s;
    }
    /* 12 + 8 + 6 + 9 + 1 + 4 + 16 = 56 */
    return r.b + sizeof(U) + e + np->next->v +
           (sizeof(node_t) == 2 * sizeof(node_ptr)) + sizeof(R) +
           (sizeof(struct Q) == 8) * 16;
}
