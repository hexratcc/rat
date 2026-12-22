// expect: 0
int plus1(int value) { return value + 1; }
int result;
void use(int (**slot)(int));
void use(int (**slot)(int)) { result = (*slot)(4); }
int main(void) { int (*callback)(int) = plus1; use(&callback); return result != 5; }
