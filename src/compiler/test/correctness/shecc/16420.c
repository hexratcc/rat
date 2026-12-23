// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
int plus2(int value) { return value + 2; }
int main(void) {
    callback_t callbacks[2] = {plus1, plus2};
    callback_t *slot = callbacks;
    return (*(slot + 1))(4) != 6;
}
