// expect: 0
#include <stdarg.h>
int plus_five(int value) { return value + 5; }
int invoke(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return va_arg(ap, int (*)(int))(4) != 9;
}
int main(void) { int (*callback)(int) = plus_five; return invoke(1, callback); }
