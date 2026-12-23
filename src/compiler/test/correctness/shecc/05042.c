// expect: 0
unsigned long long all_ones(void) { return ~0ULL; }
long long high_only(void) { return 0x100000000LL; }
int main(void) {
    return all_ones() != 0xffffffffffffffffULL || high_only() != 0x100000000LL;
}
