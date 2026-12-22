// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**slot_t)(int);
    typedef slot_t const const_slot_t;
    int (*callback)(int) = plus1;
    const_slot_t slot = &callback;
    return (*slot)(4) != 5 || sizeof(const_slot_t) != sizeof(void *);
}
