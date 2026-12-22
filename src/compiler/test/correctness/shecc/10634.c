// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int *const pointer_t, unary_t(int);
    unary_t *callback = plus1;
    return callback(7);
}
