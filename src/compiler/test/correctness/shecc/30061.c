// expect: 0
#include <stdarg.h>
long long wide_argument(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return va_arg(ap, long long);
}
int main(void) { return wide_argument(1, 1234567890123LL) != 1234567890123LL; }
