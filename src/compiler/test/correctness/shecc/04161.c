// expect: 2
unsigned long long global_value = 0x123456789abcdef0ULL;
int main(void) {
    return ((global_value >> 32) == 0x12345678ULL) +
           (((global_value + 1ULL) >> 32) == 0x12345678ULL);
}
