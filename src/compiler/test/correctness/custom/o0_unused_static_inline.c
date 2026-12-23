// expect: 0
// passes:
// unused static inline functions are not emitted, so missing() needs no definition
int missing(void);
static inline int helper(void) { return missing(); }
static inline int helper2(void) { return helper(); }
static inline int recursive(int n) { return n ? recursive(n - 1) + missing() : 0; }
static inline int odd(int n);
static inline int even(int n) { return n ? odd(n - 1) : missing(); }
static inline int odd(int n) { return n ? even(n - 1) : missing(); }
static inline int liveOdd(int n);
static inline int liveEven(int n) { return n ? liveOdd(n - 1) : 1; }
static inline int liveOdd(int n) { return n ? liveEven(n - 1) : 0; }
static inline int seven(void) { return 7; }
static int (*const table[])(void) = {seven};

int main(void) { return table[0]() - 7 + liveOdd(4); }
