// expect: 0
#include <stdarg.h>
int pointer_element_array(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return *va_arg(ap, int * (*)[2])[0][1] != 9;
}
int main(void) {
    int first = 4, second = 9;
    int *value[2] = { &first, &second };
    return pointer_element_array(1, &value);
}
