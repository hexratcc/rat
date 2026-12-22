// expect: 0
int inc(int x) { return x + 1; } int (*f)(int) = inc; int (**s)(int) = &f; int main(void) { typedef int (***l3)(int); l3 q = &s; int (**r)(int) = *q; return (*r)(3) - 4; }
