// expect: 3
// noinline() takes an empty list like gcc
static int add(int x) __attribute__((noinline()));
static int add(int x) { return x + 1; }
__attribute__((__noinline__(), unused)) static int twice(int x) { return 2 * x; }

int main(void) { return add(0) + twice(1); }
