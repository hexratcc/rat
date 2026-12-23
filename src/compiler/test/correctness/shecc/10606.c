// expect: 9
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int first_t(int), second_t(int);
    first_t *first = plus1;
    second_t *second = plus2;
    return first(3) + second(3);
}
