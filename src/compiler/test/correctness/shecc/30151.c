// expect: 0
#include <stdarg.h>
typedef int row3[3];
typedef row3 *row3_pointer;
int typedef_alias_row3(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return va_arg(ap, row3_pointer)[0][2] != 9;
}
int main(void) { row3 value = { 1, 2, 9 }; return typedef_alias_row3(1, &value); }
