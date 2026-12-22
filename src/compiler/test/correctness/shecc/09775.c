// expect: 2
int plus1(int);
int plus2(int);
int main(void) {
    { typedef int unary_t(int); unary_t plus1, plus2; }
    return plus1(1) + plus2(1);
}
int plus1(int value) { return value; }
int plus2(int value) { return value; }
