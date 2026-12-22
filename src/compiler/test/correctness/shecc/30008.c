// expect: 0
#include <stdarg.h>
struct trailing_record { int first; int second; int third; };
int after_trailing_record(int tag, struct trailing_record last, ...) {
    va_list ap;
    va_start(ap, last);
    return tag != 4 || va_arg(ap, int) != 10;
}
int main(void) {
    struct trailing_record value = {1, 2, 3};
    return after_trailing_record(4, value, 10);
}
