// expect: 3
int g(int a, int (*cb)(int, char), ...) { return a; }
int main(void) { int (*fp)(int, ...) = 0; return g(3, 0) + (fp != 0); }
