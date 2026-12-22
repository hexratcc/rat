// expect: 0
typedef int (*callback_t)(int);
int plus1(int value) { return value + 1; }
int main(void) { return ((callback_t)plus1)(4) != 5; }
