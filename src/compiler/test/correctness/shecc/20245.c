// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } int main(void) { int (*f)(int) = inc; int (**const q)(int) = &f; int (**const *p)(int) = &q; **p = dec; return f(1); }
