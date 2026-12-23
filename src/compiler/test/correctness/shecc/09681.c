// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (*volatile callback_t)(int);
    callback_t callback = plus1;
    return callback(7);
}
