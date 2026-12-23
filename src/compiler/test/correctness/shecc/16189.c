// expect: 0
int plus1(int value);
int (*callback)(int) = (plus1);
int (*addressed_callback)(int) = &(plus1);
int plus1(int value) { return value + 1; }
int main(void) { return callback(4) != 5 || addressed_callback(5) != 6; }
