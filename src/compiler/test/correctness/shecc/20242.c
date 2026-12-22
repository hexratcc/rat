// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } int main(void) { int (*const f)(int) = inc; int (*const *p)(int) = &f; return (*p)(1) - 2; }
