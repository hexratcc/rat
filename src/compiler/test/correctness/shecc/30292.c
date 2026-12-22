// expect: 0
#include <stdarg.h>
int two_dimensional_pointer_to_array(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return va_arg(ap, int (*)[2][3])[1][1][2] != 12;
}
int main(void) {
    int matrices[2][2][3] = {
        { { 1, 2, 3 }, { 4, 5, 6 } },
        { { 7, 8, 9 }, { 10, 11, 12 } }
    };
    return two_dimensional_pointer_to_array(1, matrices);
}
