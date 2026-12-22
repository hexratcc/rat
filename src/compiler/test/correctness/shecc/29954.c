// expect: 0
#include <stdarg.h>
int tenth(int count, ...) {
    va_list ap;
    int value = 0;
    va_start(ap, count);
    for (int i = 0; i < count; i++) value = va_arg(ap, int);
    va_end(ap);
    return value;
}
int main(void) { return tenth(7, 1, 2, 3, 4, 5, 6, 7) != 7; }
