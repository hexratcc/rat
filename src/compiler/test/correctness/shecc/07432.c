// expect: 4
int main(void) {
    typedef struct missing_tag missing_alias;
    missing_alias *p = 0;
    struct missing_tag { int v; } o;
    o.v = 4;
    p = &o;
    return p->v;
}
