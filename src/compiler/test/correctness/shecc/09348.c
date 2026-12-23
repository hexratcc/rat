// expect: 6
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**slots_t[2])(int);
    typedef slots_t restrict rslots_t;
    int (*callback)(int) = plus1;
    rslots_t slots = {&callback, 0};
    return (*slots[0])(5);
}
