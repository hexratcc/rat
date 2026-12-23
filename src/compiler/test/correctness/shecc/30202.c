// expect: 0
#include <stdarg.h>
typedef int *pointer;
typedef pointer row[2];
int typedef_pointer_element_array(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return *va_arg(ap, row *)[0][1] != 8;
}
int main(void) {
    int first = 3, second = 8;
    row value = { &first, &second };
    return typedef_pointer_element_array(1, &value);
}
