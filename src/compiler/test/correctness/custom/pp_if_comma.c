// expect: 0
// a parenthesized comma operator gives its right operand, here unsigned
#if (1 ? -1 : (0, 0u)) < 0
int main(void) { return 1; }
#else
int main(void) { return 0; }
#endif
