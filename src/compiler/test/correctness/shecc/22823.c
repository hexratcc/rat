// expect: 1
enum preserved_wide_rank { value = (-2147483648LL / 1LL) + 2147483647U };
int main(void) { return value < 0; }
