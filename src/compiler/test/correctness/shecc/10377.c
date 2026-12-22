// expect: 9
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (*callbacks_t[2][2][2][2])(int);
    callbacks_t callbacks = {
        {{{plus1, plus2}, {plus2, plus1}}, {{plus2, plus1}, {plus1, plus2}}},
        {{{plus2, plus1}, {plus1, plus2}}, {{plus1, plus2}, {plus2, plus1}}}
    };
    return callbacks[1][1][1][1](3) + callbacks[1][0][0][0](3);
}
