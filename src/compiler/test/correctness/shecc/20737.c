// expect: 0
enum { ZERO, ONE };
int take(int *p) { return p == 0; }
int *ret(void) { return ZERO; }
int main(void) {
    int *t = ZERO;
    char *u;
    u = ZERO;
    return !take(ZERO) || t || u || ret() || ONE + ONE != 2;
}
