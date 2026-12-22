// expect: 4
unsigned long long ternary_protected_true =
    0 ? 1 / 0 : 1U;
unsigned long long ternary_protected_false =
    1 ? 0x100000000ULL : 1 / 0;
unsigned long long ternary_protected_nested =
    0 ? 1 / 0 : 1 ? 0x100000000ULL : 1 / 0;
unsigned long long ternary_protected_logical_condition =
    (0 && 1 / 0) ? 1 / 0 : 0x100000000ULL;
int main(void) {
    return (ternary_protected_true == 1ULL) +
           (ternary_protected_false == 0x100000000ULL) +
           (ternary_protected_nested == 0x100000000ULL) +
           (ternary_protected_logical_condition == 0x100000000ULL);
}
