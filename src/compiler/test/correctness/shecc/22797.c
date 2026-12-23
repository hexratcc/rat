// expect: 0
enum typed_sizeof_values { first = sizeof(int) + 1U,
                           second = 0 ? sizeof(int) : 1U };
int main(void) { return first + second - 6; }
