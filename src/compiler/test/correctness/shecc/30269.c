// expect: 0
#include <stdarg.h>
typedef char *text;
int typedef_pointer_declarator_element(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return *va_arg(ap, text (*)[2])[0][1] != 'c';
}
int main(void) {
    text value[2] = { "ab", "cd" };
    return typedef_pointer_declarator_element(1, &value);
}
