// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    int (*callback)(int) = plus1;
    int (**other)(int) = &callback;
    int (**slot)(int) = other;
    return (*slot)(4) != 5;
}
