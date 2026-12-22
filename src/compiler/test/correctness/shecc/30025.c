// expect: 0
#include <stdarg.h>
struct varargs_result { int count; int first; int second; };
struct varargs_result collect(int count, ...) {
    struct varargs_result result;
    va_list ap;
    va_start(ap, count);
    result.count = count;
    result.first = va_arg(ap, int);
    result.second = va_arg(ap, int);
    va_end(ap);
    return result;
}
int main(void) {
    struct varargs_result r = collect(3, 40, 50);
    return r.count != 3 || r.first != 40 || r.second != 50;
}
