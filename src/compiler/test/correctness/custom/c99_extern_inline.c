// expect: 0
// extern inline gives an external definition
extern inline int twice(int x) { return 2 * x; }

int (*volatile twicePtr)(int) = twice;

int main(void) { return twice(20) + twicePtr(1) != 42; }
