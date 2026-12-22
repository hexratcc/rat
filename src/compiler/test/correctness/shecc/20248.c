// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } int main(void) { int (*volatile f)(int) = inc; int (*volatile *p)(int) = &f; *p = dec; return f(3) - 2; }
