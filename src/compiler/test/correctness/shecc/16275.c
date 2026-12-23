// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
callback_t maker(void) { callback_t callback = plus1; return callback; }
int main(void) { return maker()(4) != 5; }
