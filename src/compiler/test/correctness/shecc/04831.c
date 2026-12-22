// expect: 3
int main(void) {
    unsigned long long value = 0x123456789abcdef0ULL;
    return ((value / 0x100000000ULL) == 0x12345678ULL) +
           ((value % 0x100000000ULL) == 0x9abcdef0ULL) +
           ((0x100000000ULL / 3ULL) == 1431655765ULL);
}
