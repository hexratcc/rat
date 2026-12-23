// expect: 0
enum conditional_range { value = 0 ? 2147483648 : 1 };
int main(void) { return value - 1; }
