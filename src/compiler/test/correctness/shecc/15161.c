// expect: 25
int main() {
    int x;
    int *p;
    x = 10;
    p = &x;       /* pointer declaration and assignment */
    p[0] = 25;    /* array-style assignment immediately after */
    return x;
}
