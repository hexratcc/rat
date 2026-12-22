// expect: 0
int plus1(int value) { return value + 1; }
int (*callback)(int) = plus1;
int (**slot)(int) = &callback;
int main(void) { return (*slot)(4) != 5; }
