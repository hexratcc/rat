// expect: 0
int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } typedef int (**restrict *slot_t)(int); int (*f)(int) = inc; int (**s)(int) = &f; int main(void) { slot_t t = &s; return (**t)(1) - 2; }
