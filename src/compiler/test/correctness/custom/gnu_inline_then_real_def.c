// expect: 0
// a real definition may follow the gnu_inline one, glibc and GMP do this
extern inline __attribute__((gnu_inline)) int twice(int x) { return 2 * x; }

int callEarly(int x) { return twice(x); }

int twice(int x) { return x ? 2 * x : 7; }

int (*volatile twicePtr)(int) = twice;

int main(void) { return callEarly(20) != 40 || twicePtr(0) != 7; }
