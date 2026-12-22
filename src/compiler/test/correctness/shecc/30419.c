// expect: 0
#include <stdarg.h>
int inspect(int count, ...) {
    int *pointer;
    va_list ap, copy;
    va_start(ap, count);
    va_copy(copy, ap);
    va_arg(ap, int);
    pointer = va_arg(ap, int *);
    int value = va_arg(copy, int);
    va_end(copy);
    va_end(ap);
    return value != 4 || *pointer != 9;
}
int main(void) { int marker = 9; return inspect(2, 4, &marker); }
