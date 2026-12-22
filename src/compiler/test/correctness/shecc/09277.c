// expect: 6
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**restrict slots_t[2])(int);
    int (*first)(int) = plus1;
    slots_t slots = {&first, 0};
    return (*slots[0])(5);
}
