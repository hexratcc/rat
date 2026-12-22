// expect: 0
int plus1(int value) { return value + 1; }
int invoke(int (*)(int));
int invoke(int (* const callback)(int)) { return callback(4) - 5; }
int main(void) { int (*callback)(int) = plus1; return invoke(callback); }
