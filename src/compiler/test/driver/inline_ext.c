int twice(int x) { return 2 * x; }
int thrice(int x) { return 3 * x; }

int use_twice(void);
int half(int x);

int main(void) { return use_twice() + twice(1) + half(0) != 42; }
