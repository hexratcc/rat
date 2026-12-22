// expect: 0
struct triple { char c; int v; short s; };
typedef struct triple trio[2];
struct triple store[2] = {{1, 2, 3}, {4, 5, 6}};
trio *trios(void) { return &store; }
int sum(struct triple t) { return t.c * 100 + t.v * 10 + t.s; }
int main(void)
{
    struct triple copy = trios()[0][1];
    struct triple next = {7, 8, 9};
    if (copy.c != 4 || copy.v != 5 || copy.s != 6)
        return 1;
    if (sum(trios()[0][0]) != 123 || trios()[0][1].s != 6)
        return 2;
    copy = trios()[0][0];
    if (copy.c != 1 || copy.s != 3)
        return 3;
    trios()[0][1] = next;
    if (store[1].c != 7 || store[1].v != 8 || store[1].s != 9)
        return 4;
    if (sizeof(trios()[0][1]) != sizeof(struct triple))
        return 5;
    return 0;
}
