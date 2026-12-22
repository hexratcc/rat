// expect: 1
enum signed_minimum { value = -2147483648 };
int main(void) { return value < 0; }
