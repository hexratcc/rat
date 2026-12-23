// expect: 9
int main(void) { int f(void), g = f(); return g; }
int f(void) { return 9; }
