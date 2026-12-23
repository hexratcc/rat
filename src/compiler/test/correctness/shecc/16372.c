// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    callback_t callbacks[2][1] = {{plus1}, {plus2}};
    return callbacks[1][0](4) != 6;
}
