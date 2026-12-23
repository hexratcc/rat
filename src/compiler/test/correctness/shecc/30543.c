// expect: 0
__extension__ typedef int myint;
static __inline__ int twice(int x) __attribute__((always_inline));
static __inline__ int twice(int x) { return x * 2; }
void stop(void) __attribute__((noreturn, __unused__));
void stop(void) { for (;;) ; }
struct __attribute__((packed)) P { char c; int i; };
int main(void) {
    __const int k = 4;
    volatile myint v = __extension__ 3;
    char * __restrict__ p = 0;
    int f __attribute__((unused)) = 1;
    return twice(k) + v + (p != 0) - 11 + f - 1;
}
