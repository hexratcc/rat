// expect: 0
typedef int (**slot_t)(int); int inc(int x) { return x + 1; } int dec(int x) { return x - 1; } int (*cb)(int) = inc; slot_t *get(void) { static slot_t s = &cb; return &s; } int main(void) { slot_t *s = get(); return (**get())(2) - 3 + (**s)(1) - 2; }
