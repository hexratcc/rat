// expect: 0
int main(void) {
    unsigned long long low = 0xffffffffULL;
    unsigned long long high = 0x100000000ULL;
    low |= ~0;
    high &= 0xffffffffULL;
    return low != 0xffffffffffffffffULL || high != 0;
}
