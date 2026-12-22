// expect: 0
int plus1(int value) { return value + 1; }
int main(void) {
    int (*callback)(int) = plus1;
    int (**a)(int) = &callback;
    int (**b)(int) = &callback;
    int flag = 0;
    int (**slot)(int) = flag ? a : b;
    return (*slot)(4) != 5;
}
