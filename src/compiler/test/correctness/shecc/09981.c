// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**slot_t)(int);
    typedef slot_t slot_alias_t;
    int (*callback)(int) = plus1;
    slot_alias_t slot = &callback;
    return (*slot)(4) != 5;
}
