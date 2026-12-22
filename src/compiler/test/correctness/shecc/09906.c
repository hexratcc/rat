// expect: 9
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (*callback_t)(int);
    typedef callback_t callback_alias_t;
    callback_alias_t callback = plus2;
    return callback(7);
}
