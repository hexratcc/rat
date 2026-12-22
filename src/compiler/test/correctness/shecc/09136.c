// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**slots_t[2])(int);
    int (*first)(int) = plus1;
    int (*second)(int) = plus1;
    slots_t slots = {&first, &second};
    return (*slots[1])(7);
}
