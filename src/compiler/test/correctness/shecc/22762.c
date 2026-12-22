// expect: 1
enum suffixed_signed_minimum { value = -2147483648L };
int main(void) { return value < 0; }
