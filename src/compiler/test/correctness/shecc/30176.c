// expect: 0
#include <stdarg.h>
struct item { int value; };
int direct_aggregate_pointer_to_array(int count, ...) {
    va_list ap;
    va_start(ap, count);
    struct item result = va_arg(ap, struct item (*)[2])[0][1];
    return result.value != 8;
}
int main(void) { struct item value[2] = {{4}, {8}}; return direct_aggregate_pointer_to_array(1, &value); }
