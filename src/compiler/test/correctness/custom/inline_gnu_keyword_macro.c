// expect: 0
// __inline__ is a keyword, so a macro may expand inline to it
#define inline __inline__
static __inline__ int twice(int x) { return 2 * x; }
static inline int thrice(int x) { return 3 * x; }
static __inline int half(int x) { return x / 2; }
int main(void) { return twice(21) + thrice(1) + half(4) - 47; }
