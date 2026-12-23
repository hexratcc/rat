// expect: 42
static int helper(void);
int helper(void) { return 42; }
int main(void) { return helper(); }
