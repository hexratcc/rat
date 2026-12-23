// expect: 0
#include <stdarg.h>
int once(int count, ...) {
    va_list cursors[2];
    int i = 0;
    va_start(cursors[0], count);
    int value = va_arg(cursors[i++], int);
    return value != 12 ? 1 : i != 1 ? 2 : 0;
}
int main(void) { return once(1, 12); }
