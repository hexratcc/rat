// expect: 2
unsigned long long identity_wide(unsigned long long value) { return value; }
int main(void) {
    unsigned long long value = identity_wide(0x123456789abcdef0ULL);
    return ((value >> 32) == 0x12345678ULL) +
           ((value - 0x1234567800000000ULL) == 0x9abcdef0ULL);
}
