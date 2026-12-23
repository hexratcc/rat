// expect: 0
int g(void) { return 3; }
int main(void) {
    int x = 1, (*h)(void) = g, (*k)(void) = &g, *p = 0, *q = &x;
    char *e = 0, *s = "x";
    return h() + k() + x != 7 || p || *q != 1 || e || s[0] != 'x';
}
