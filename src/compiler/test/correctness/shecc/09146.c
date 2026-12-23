// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**slots_t[2])(int);
    typedef slots_t slots_alias_t;
    int (*callback)(int) = plus1;
    slots_alias_t slots = {0, &callback};
    return sizeof(slots_t) != 2 * sizeof(void *) || (*slots[1])(4) != 5;
}
