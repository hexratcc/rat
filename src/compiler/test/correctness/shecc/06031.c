// expect: 0
int inc(int x) { return x + 1; }
typedef int (*const cfn_t)(int);
typedef cfn_t carr_t[2];
typedef carr_t *crows_t;
const cfn_t fa[2] = {inc, inc};
int main(void) { crows_t r = &fa; return 0; }
