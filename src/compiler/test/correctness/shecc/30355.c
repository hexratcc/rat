// expect: 42
#include <stdarg.h>
int pick(int count, ...) {
    typedef long long wide;
    va_list ap;
    va_start(ap, count);
    wide first = va_arg(ap, wide);
    int second = va_arg(ap, int const unsigned);
    va_end(ap);
    return (int) first + second;
}
int main(void) { return pick(2, (long long) 2, 40); }
