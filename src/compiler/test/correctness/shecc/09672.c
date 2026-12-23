// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (*callback_t)(int);
    typedef callback_t const const_callback_t;
    const_callback_t callback = plus1;
    return callback(7);
}
