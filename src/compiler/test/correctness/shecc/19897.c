// expect: 0
int f(int);
int f(c) char c; { return c; }
int main(void) { return f(65) - 65; }
