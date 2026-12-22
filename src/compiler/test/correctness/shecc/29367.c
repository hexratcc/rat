// expect: 42
static int increment(int value) { return value + 1; }
struct callback { int padding; int (*call)(int); };
static struct callback value = {0, &increment};
int main(void) { return value.call(41); }
