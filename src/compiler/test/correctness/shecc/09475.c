// expect: 0
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    typedef int (**slots_t[2][2][2][2])(int);
    typedef slots_t slots_alias_t;
    int (*first)(int) = plus1;
    int (*second)(int) = plus2;
    slots_alias_t slots = {
        {{{&first, 0}, {0, 0}}, {{0, 0}, {0, 0}}},
        {{{0, 0}, {0, 0}}, {{0, 0}, {0, &second}}}
    };
    slots[0][0][0][0] = &second;
    return sizeof(slots_t) != 16 * sizeof(void *) ||
           (*slots[0][0][0][0])(5) != 7;
}
