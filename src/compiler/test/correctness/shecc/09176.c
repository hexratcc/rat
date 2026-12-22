// expect: 0
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**slots_t[2])(int);
    int (*first)(int) = plus1;
    int (*second)(int) = plus2;
    slots_t slots = {&first, 0};
    slots[0] = &second;
    if ((*slots[0])(5) != 7)
        return 1;
    slots[0] = 0;
    return slots[0] != 0;
}
