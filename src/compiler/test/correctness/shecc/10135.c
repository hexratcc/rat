// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**slot_t)(int);
    typedef slot_t volatile vslot_t;
    int (*callback)(int) = plus1;
    vslot_t slot = &callback;
    return (*slot)(4) != 5;
}
