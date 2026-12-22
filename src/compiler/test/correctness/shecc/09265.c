// expect: 7
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**volatile slots_t[2])(int);
    int (*first)(int) = plus1;
    int (*second)(int) = plus2;
    slots_t slots = {&first, 0};
    slots[0] = &second;
    return (*slots[0])(5);
}
