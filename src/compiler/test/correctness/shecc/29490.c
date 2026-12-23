// expect: 1
int main(void) { for (register int value = 1; value; value--) return value; return 0; }
