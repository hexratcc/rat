// expect: 0
enum wide_intermediates { one = 2147483648L - 2147483647L,
                          zero = 2147483648L - 2147483648L,
                          minimum = -2147483649L + 1L };
int main(void) { return one + zero + (minimum < 0) - 2; }
