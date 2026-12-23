// expect: 0
#include <stdarg.h>
typedef char *text;
typedef text words[2];
int typedef_char_pointer_element(int count, ...) {
    va_list ap;
    va_start(ap, count);
    return *va_arg(ap, words *)[0][1] != 'c';
}
int main(void) {
    words value = { "ab", "cd" };
    return typedef_char_pointer_element(1, &value);
}
