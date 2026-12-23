// expect: 7
unsigned long long logical_protected_and =
    0 && (1 / 0) ? 0x100000000ULL : 1U;
unsigned long long logical_protected_or =
    1 || (1 / 0) ? 0x100000000ULL : 1U;
unsigned long long logical_direct_protected_and =
    0 && 1 / 0 ? 0x100000000ULL : 1U;
unsigned long long logical_direct_protected_or =
    1 || 1 / 0 ? 0x100000000ULL : 1U;
unsigned long long logical_protected_chain =
    0 && 1 / 0 + 1 ? 0x100000000ULL : 1U;
unsigned long long logical_nested_protected_and =
    0 && (1 || 1 / 0) ? 0x100000000ULL : 1U;
unsigned long long logical_nested_protected_or =
    1 || (0 && 1 / 0) ? 0x100000000ULL : 1U;
int main(void) {
    return (logical_protected_and == 1ULL) +
           (logical_protected_or == 0x100000000ULL) +
           (logical_direct_protected_and == 1ULL) +
           (logical_direct_protected_or == 0x100000000ULL) +
           (logical_protected_chain == 1ULL) +
           (logical_nested_protected_and == 1ULL) +
           (logical_nested_protected_or == 0x100000000ULL);
}
