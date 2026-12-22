// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int *int_ptr, unary_t(int);
    int value = 7;
    int_ptr pointer = &value;
    unary_t *callback = plus1;
    return callback(*pointer);
}
