// expect: 8
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (*callbacks_t[2][2])(int);
    typedef callbacks_t callbacks_alias_t;
    callbacks_alias_t callbacks = {{plus1, plus2}, {plus2, plus1}};
    return callbacks[0][1](6);
}
