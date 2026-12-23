// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
int main(void) {
    callback_t callback = plus1;
    callback_t *slot = &callback;
    return (*slot)(4) != 5;
}
