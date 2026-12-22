// expect: 0
#include <stdarg.h>
typedef int *int_pointer;
struct item { int value; };
int type_names(int count, ...) {
    va_list ap;
    va_start(ap, count);
    unsigned int u = va_arg(ap, unsigned int);
    unsigned long l = va_arg(ap, unsigned long);
    const int *p = va_arg(ap, const int *);
    int_pointer q = va_arg(ap, int_pointer);
    struct item *r = va_arg(ap, struct item *);
    va_end(ap);
    return u != 7U || l != 8UL || *p != 9 || *q != 10 || r->value != 11;
}
int main(void) {
    int p = 9, q = 10;
    struct item r = { 11 };
    return type_names(5, 7U, 8UL, &p, &q, &r);
}
