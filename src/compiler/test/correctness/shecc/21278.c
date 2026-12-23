// expect: 4
/* An empty parameter list is not a prototype in C99. */
int legacy() { return 4; }
int main(void) { return legacy(1, 2); }
