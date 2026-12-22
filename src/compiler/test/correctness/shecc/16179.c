// expect: 0
int plus1(int value) { return value + 1; }
int invoke(int (*callback)(int)) { return callback(4) - 5; }
int main(void) {
    return invoke(plus1) || invoke(&plus1) || invoke((plus1));
}
