// expect: 0
#include <stdarg.h>
struct item { int first; int second; };
typedef struct item item_t;
int aggregate_pointer_to_array(int count, ...) {
    va_list ap;
    va_start(ap, count);
    item_t result = va_arg(ap, item_t (*)[2])[0][1];
    return result.second != 9;
}
int main(void) { item_t value[2] = {{1, 2}, {3, 9}}; return aggregate_pointer_to_array(1, &value); }
