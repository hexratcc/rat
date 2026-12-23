// expect: 0
int discarded_ternary_object;
unsigned long long discarded_ternary = 0 ? discarded_ternary_object : 1U;
int main(void) { return discarded_ternary != 1U; }
