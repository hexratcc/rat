// expect: 7
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**slots_t[2])(int);
    typedef slots_t volatile vslots_t;
    int (*first)(int) = plus1;
    int (*second)(int) = plus2;
    vslots_t slots = {&first, 0};
    slots[0] = &second;
    return (*slots[0])(5);
}
