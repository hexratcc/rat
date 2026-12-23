// expect: 0
#include <stdarg.h>
long long split(int a, int b, int c, int d, int e, int f, int g, long long h) {
    return (a + b + c + d + e + f + g) * 1000 + h * 10;
}
long long after(long long a, int b, int c, int d, int e, int f, long long g,
                int h) {
    return a * 3 + (b + c + d + e + f) * 1000 + g * 10 + h;
}
long long odd(int a, long long b, int c) { return a * 100 + b * 10 + c; }
long long unnamed(int a, int b, int c, int d, int e, int f, int g, ...) {
    va_list ap;
    long long x;
    va_start(ap, g);
    x = va_arg(ap, long long);
    va_end(ap);
    return (a + b + c + d + e + f + g) + x * 5;
}
typedef long long (*after_t)(long long, int, int, int, int, int, long long, int);
int main(void) {
    after_t callback = after;
    return split(1, 2, 3, 4, 5, 6, 7, 0x800000009LL) !=
               28000 + 0x800000009LL * 10 ||
           after(0x100000000LL, 1, 2, 3, 4, 5, -0x800000009LL, 11) !=
               0x300000000LL + 15000 - 0x800000009LL * 10 + 11 ||
           callback(0x100000000LL, 1, 2, 3, 4, 5, -0x800000009LL, 11) !=
               0x300000000LL + 15000 - 0x800000009LL * 10 + 11 ||
           odd(1, 0x100000000LL, 2) != 100 + 0xa00000000LL + 2 ||
           unnamed(1, 2, 3, 4, 5, 6, 7, -0x300000000LL) != 28 - 0xf00000000LL;
}
