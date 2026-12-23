// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } struct S { int (*cb)(int); }; struct S s = {inc}; int main(void) { const struct S *p = &s; return p->cb(1) + (*p).cb(1) - 4; }
