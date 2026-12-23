// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (*callback_t)(int), unary_t(int);
    callback_t callback = plus1;
    unary_t *alias_callback = callback;
    return alias_callback(7);
}
