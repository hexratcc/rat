// expect: 8
int plus1(int value) { return value + 1; }
int main(void) {
    for (typedef int (*callbacks_t[1][1][1][1])(int); ; ) {
        callbacks_t callbacks = {{{{plus1}}}};
        return callbacks[0][0][0][0](7);
    }
}
