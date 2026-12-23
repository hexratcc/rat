// expect: 29
#include <stdarg.h>
struct wide_item { int first; int second; int third; };
int pick_wide_item(int count, ...) {
    va_list ap;
    va_start(ap, count);
    struct wide_item result = va_arg(ap, struct wide_item (*)[2])[0][1];
    return result.second + result.third;
}
int main(void) {
    struct wide_item items[2] = {{1, 2, 3}, {4, 9, 20}};
    return pick_wide_item(1, &items);
}
