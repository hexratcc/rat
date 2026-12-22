// expect: 0
unsigned long long mask(unsigned long long x) { return x & 0xffffffffULL; }
unsigned long long fill(unsigned long long x) { return x | 0xffffffffULL; }
long long times(long long x) { return x * 0xffffffffLL; }
unsigned long long scale(unsigned long long x) { return x * 0x100000004ULL; }
unsigned long long part(unsigned long long x) { return x / 0x100000004ULL; }
long long all_ones(long long x) { return x | -1; }
int main(void) {
    return mask(0x123456789ULL) != 0x23456789ULL ||
           fill(0x123456789ULL) != 0x1ffffffffULL ||
           times(2) != 0x1fffffffeLL || scale(3) != 0x30000000cULL ||
           part(0x300000010ULL) != 3 || all_ones(5) != -1LL;
}
