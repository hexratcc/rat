// expect: 2
int main(void) {
    unsigned long long quotient = 0x100000000ULL;
    unsigned long long remainder = 0x100000001ULL;
    int divisor = 2;
    quotient /= divisor;
    remainder %= 3;
    return (quotient == 0x80000000ULL) + (remainder == 2ULL);
}
