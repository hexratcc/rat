// expect: 0
int plus1(int value) { return value + 1; }
int (*callbacks[2])(int) = { (plus1), &(plus1) };
int main(void) { return callbacks[0](7) != 8 || callbacks[1](8) != 9; }
