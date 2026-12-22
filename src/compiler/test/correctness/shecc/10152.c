// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    int (*callback)(int) = plus1;
    int (**slot)(int) = &callback;
    return (*slot)(7);
}
