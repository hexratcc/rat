// expect: 3
int main(void) {
    unsigned long long value = 0x100000000ULL;
    unsigned long long pattern = 0x123456789abcdef0ULL;
    return ((value >> 32) == 1ULL) +
           ((pattern >> 32) == 0x12345678ULL) +
           ((value + 7ULL) == 0x100000007ULL);
}
