// expect: 0
#include <stdarg.h>
struct payload { int first; int second; int third; };
union word { int value; int other; };
int consume(int count, ...) {
    va_list ap;
    va_start(ap, count);
    struct payload item = va_arg(ap, struct payload);
    union word choice = va_arg(ap, union word);
    int sum = item.first + item.second + item.third + choice.value;
    item.first = 99;
    va_end(ap);
    return sum;
}
int main(void) {
    struct payload value = { 1, 2, 3 };
    union word choice = { 4 };
    return consume(2, value, choice) != 10 || value.first != 1;
}
