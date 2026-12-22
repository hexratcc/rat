// expect: 0
#include <stdarg.h>
typedef int *pointer;
int parenthesized_pointer_element_width(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return *va_arg(ap, pointer (*)[2])[0][1] != 8;
}
int main(void) {
    int pair[2] = { 8, 5 };
    pointer value[2] = { &pair[1], &pair[0] };
    return parenthesized_pointer_element_width(1, &value);
}
