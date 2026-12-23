// expect: 0
#include <stdarg.h>
int after_wide(long long last, ...) {
    va_list ap;
    va_start(ap, last);
    return va_arg(ap, int);
}
int main(void) { return after_wide(0, 4) != 4; }
