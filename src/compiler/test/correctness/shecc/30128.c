// expect: 0
#include <stdarg.h>
typedef int row[2];
int typedef_pointer_to_array(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return va_arg(ap, row *)[0][1] != 9;
}
int main(void) { row value = { 4, 9 }; return typedef_pointer_to_array(1, &value); }
