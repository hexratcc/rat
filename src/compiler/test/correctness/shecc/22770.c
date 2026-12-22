// expect: 0
enum unsigned_int_range { zero = 0U, maximum = 2147483647U,
                          value = -1U + 1U };
int main(void) { return zero + maximum - 2147483647 + value; }
