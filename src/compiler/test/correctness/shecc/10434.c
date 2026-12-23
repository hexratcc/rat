// expect: 7
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (*callbacks_t[2][2][2])(int);
    typedef callbacks_t callbacks_alias_t;
    callbacks_alias_t callbacks = {
        {{plus1, plus2}, {plus2, plus1}},
        {{plus2, plus1}, {plus1, plus2}}
    };
    return callbacks[1][0][1](6) + (sizeof(callbacks_alias_t) != 8 * sizeof(void *));
}
