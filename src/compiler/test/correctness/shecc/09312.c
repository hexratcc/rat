// expect: 7
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**slots_t[2])(int);
    typedef slots_t const cslots_t;
    int (*callback)(int) = plus1;
    cslots_t slots = {&callback, 0};
    *slots[0] = plus2;
    return (*slots[0])(5);
}
