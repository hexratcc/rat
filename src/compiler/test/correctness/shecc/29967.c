// expect: 0
#include <stdarg.h>
int after_char(char last, ...) {
    va_list ap;
    va_start(ap, last);
    return va_arg(ap, int);
}
int after_pointer(int *last, ...) {
    va_list ap;
    va_start(ap, last);
    return va_arg(ap, int);
}
int main(void) {
    int value = 0;
    return after_char(0, 2) != 2 || after_pointer(&value, 3) != 3;
}
