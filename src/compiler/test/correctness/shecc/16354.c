// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
int main(void) {
    callback_t callbacks[1] = {plus1};
    return callbacks[0](4) != 5;
}
