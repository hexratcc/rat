// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int unary_t(int);
    unary_t declared_function, *slot = plus1;
    return slot(4) != 5;
}
