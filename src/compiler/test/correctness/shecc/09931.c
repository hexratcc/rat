// expect: 8
int plus1(int value) { return value + 1; }
int apply(int (*callback)(int), int value) { return callback(value); }
int main(void) {
    typedef int (*callback_t)(int);
    extern int apply(callback_t, int);
    return apply(plus1, 7);
}
