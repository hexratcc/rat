// expect: 9
int plus1(int);
int main(void) {
    typedef int unary_t(int);
    extern unary_t plus1, plus2;
    return plus1(3) + plus2(3);
}
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
