// expect: 7
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**const slots_t[2])(int);
    int (*first)(int) = plus1;
    slots_t slots = {&first, 0};
    *slots[0] = plus2;
    return (*slots[0])(5);
}
