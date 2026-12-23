// expect: 13
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (*volatile callbacks_t[2])(int);
    callbacks_t callbacks;
    callbacks[0] = plus1;
    callbacks[1] = plus2;
    callbacks[0] = callbacks[1];
    return callbacks[0](5) + callbacks[1](4);
}
