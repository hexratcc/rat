// expect: 0
int a[1 ? 2 : 1 / 0];
int main(void) { return sizeof(a) / sizeof(a[0]) - 2; }
