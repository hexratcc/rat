// expect: 23
int plus1(int x) { return x + 1; }
int plus2(int x) { return x + 2; }
int invoke(int value) {
    static int (*callbacks[2])(int) = {plus1, &plus2};
    return callbacks[0](value) + callbacks[1](value);
}
int main(void) { return invoke(10); }
