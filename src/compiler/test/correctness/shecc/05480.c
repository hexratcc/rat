// expect: 0
#include <stdarg.h>
int named(int a, int b, int c, int d, int e, int f, int g, ...) {
    va_list ap;
    int x;
    va_start(ap, g);
    x = va_arg(ap, int);
    va_end(ap);
    return a + b + c + d + e + f * g + x;
}
int main(void) { return named(1, 2, 3, 4, 5, 6, 7, 100) != 157; }
