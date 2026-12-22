// expect: 0
typedef int (*callback_t)(int);
typedef callback_t *callback_slot_t;
int plus1(int value) { return value + 1; }
int main(void) {
    callback_t callback = plus1;
    callback_slot_t slots[1] = {&callback};
    return (*slots[0])(4) != 5;
}
