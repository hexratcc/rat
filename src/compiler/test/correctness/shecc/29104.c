// expect: 0
int plus1(int value) { return value + 1; }
int legacy(int (*)());
int legacy(int (*callback)(int)) { return callback(3) - 4; }
int main(void) { int (*callback)(int) = plus1; return legacy(callback); }
