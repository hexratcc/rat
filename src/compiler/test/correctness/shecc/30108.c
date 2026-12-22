// expect: 0
#include <stdarg.h>
int direct_pointer_to_array(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return va_arg(ap, int (*)[2])[0][1] != 7;
}
int main(void) { int row[2] = { 1, 7 }; return direct_pointer_to_array(1, &row); }
