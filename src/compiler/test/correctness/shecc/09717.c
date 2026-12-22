// expect: 8
int main(void) {
    typedef int unary_t(int);
    unary_t plus1;
    return plus1(7);
}
int plus1(int value) { return value + 1; }
