// expect: 7
typedef int voidptr;
int add(voidptr a, int b) { return a + b; }
int main(void) { return add(3, 4); }
