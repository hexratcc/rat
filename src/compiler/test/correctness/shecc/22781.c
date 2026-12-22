// expect: 1
enum explicit_reset { maximum = 2147483647, reset = 0, successor };
int main(void) { return successor; }
