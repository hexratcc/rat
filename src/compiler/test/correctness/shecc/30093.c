// expect: 0
#include <stdarg.h>
enum colour { red = 3, blue = 7 };
int enum_argument(int count, ...) {
    va_list ap;
    va_start(ap, count);
    enum colour shade = va_arg(ap, enum colour);
    va_end(ap);
    return shade != blue;
}
int main(void) {
    return enum_argument(1, blue);
}
