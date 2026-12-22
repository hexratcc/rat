// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    typedef int (**const restrict slot_t)(int);
    int (*callback)(int) = plus1;
    slot_t slot = &callback;
    return (*slot)(4) != 5;
}
