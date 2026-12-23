// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
int main(void) {
    callback_t callback = (0, plus1);
    return callback(4) != 5;
}
