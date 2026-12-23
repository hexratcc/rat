// expect: 23
int plus1(int x) { return x + 1; }
int plus2(int x) { return x + 2; }
int (*callbacks[2][2])(int) = {{plus1, &plus2}, {plus2, plus1}};
int main(void) { return callbacks[1][0](10) + callbacks[1][1](10); }
