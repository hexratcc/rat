// expect: 0
int increment(int value) { return value + 1; }
int apply(int (*callbacks[static 1])(int)) { return callbacks[0](2) != 3; }
int main(void) { int (*callback)(int) = increment; return apply(&callback); }
