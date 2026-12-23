// expect: 2
enum typed_named_values { first = 1, second = first + 1U };
int main(void) { return second; }
