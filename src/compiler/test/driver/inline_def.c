// plain inline and gnu_inline extern inline give no external definition
inline int twice(int x) { return 2 * x; }
extern inline __attribute__((gnu_inline)) int thrice(int x) { return 3 * x; }
inline __attribute__((gnu_inline)) int half(int x) { return x / 2; }

int use_twice(void) { return twice(20) + thrice(0); }
