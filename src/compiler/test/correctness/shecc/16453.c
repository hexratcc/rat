// expect: 0
int plus1(int value) { return value + 1; }
int apply(int offset, int (*callback)(int)) {
    return offset + callback(4) - 7;
}
int main(void) {
    int (*indirect)(int, int (*)(int)) = apply;
    return apply(2, plus1) || indirect(2, plus1);
}
