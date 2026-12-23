// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**restrict slot_t)(int);
    int (*callback)(int) = plus1;
    slot_t slot = &callback;
    slot = &callback;
    return (*slot)(4) != 5;
}
