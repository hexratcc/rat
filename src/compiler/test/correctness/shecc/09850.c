// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int unary_t(int);
    extern unary_t plus1;
    return plus1(7);
}
