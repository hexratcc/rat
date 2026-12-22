// expect: 0
struct holder { int (*callback)(int); };
int plus1(int value) { return value + 1; }
struct holder global_holder = { (plus1) };
int main(void) { return global_holder.callback(6) != 7; }
