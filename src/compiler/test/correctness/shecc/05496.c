// expect: 0
#include <stdarg.h>
long long sum(int n, ...) {
    va_list ap;
    long long s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) {
        if (i % 2)
            s = s * 3 + va_arg(ap, int);
        else
            s = s * 3 + va_arg(ap, long long);
    }
    va_end(ap);
    return s;
}
/* Eight named words fill the RISC-V argument registers, so saving the words
 * passed on the stack goes through a7 after h has been saved from it.
 */
int eighth(int a, int b, int c, int d, int e, int f, int g, int h, ...) {
    va_list ap;
    int cells[1];
    va_start(ap, h);
    cells[0] = h;
    va_end(ap);
    return cells[0];
}
int main(void) {
    return eighth(1, 2, 3, 4, 5, 6, 7, 8) != 8 ||
           sum(4, 0x100000000LL, 2, 0x300000000LL, 4) !=
               ((0x100000000LL * 3 + 2) * 3 + 0x300000000LL) * 3 + 4 ||
           sum(7, 1LL, 2, -3LL, 4, 0x500000000LL, 6, 7LL) !=
               (((((1LL * 3 + 2) * 3 - 3) * 3 + 4) * 3 + 0x500000000LL) * 3 + 6) * 3 + 7;
}
