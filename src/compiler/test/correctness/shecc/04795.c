// expect: 3
unsigned long long global_quotient =
    0x123456789abcdef0ULL / 0x100000000ULL;
unsigned long long global_remainder =
    0x123456789abcdef0ULL % 0x100000000ULL;
int main(void) {
    return (global_quotient == 0x12345678ULL) +
           (global_remainder == 0x9abcdef0ULL) +
           ((global_quotient << 32) == 0x1234567800000000ULL);
}
