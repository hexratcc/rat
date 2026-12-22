// expect: 8
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**slots_t[2][2])(int);
    int (*first)(int) = plus1;
    int (*second)(int) = plus2;
    slots_t slots = {{&first, &first}, {&second, &first}};
    return (*slots[1][0])(6);
}
