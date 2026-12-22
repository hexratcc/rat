// expect: 0
typedef int (*const cfn_t)(int); typedef int (*fn_t)(int); int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } cfn_t g = dec; int main(void) { cfn_t f = inc; cfn_t *p = &f; cfn_t **pp = &p; fn_t h = inc; fn_t *q = &h; *q = dec; p = &g; *pp = &g; return (*p)(5) != 4 || (**pp)(3) != 2 || h(1) != 0; }
