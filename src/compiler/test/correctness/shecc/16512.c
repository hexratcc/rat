// expect: 23
int plus1(int x) { return x + 1; }
int plus2(int x) { return x + 2; }
int main(void) {
    int (*callbacks[2])(int) = {plus1, &plus2};
    return callbacks[0](10) + callbacks[1](10);
}
