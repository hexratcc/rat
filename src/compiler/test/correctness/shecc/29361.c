// expect: 42
int increment(int value) { return value + 1; }
struct callback { int (*call)(int); };
static struct callback value = {increment};
int main(void) { return value.call(41); }
