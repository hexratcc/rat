// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    int (*callback)(int) = plus1;
    int (**slot)(int) = &callback;
    int (**other)(int) = slot;
    slot = other;
    return (*slot)(4) != 5;
}
