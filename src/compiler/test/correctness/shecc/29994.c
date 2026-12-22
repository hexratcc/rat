// expect: 0
#include <stdarg.h>
struct named_record { int first; int second; int third; };
int after_record(struct named_record last, ...) {
    va_list ap;
    va_start(ap, last);
    return va_arg(ap, int);
}
int main(void) {
    struct named_record value = {1, 2, 3};
    return after_record(value, 9) != 9;
}
