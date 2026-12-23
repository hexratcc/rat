// expect: 4
int main(void) {
    unsigned long long all = 18446744073709551615ULL;
    long long min = -9223372036854775808LL;
    return (all == 0xffffffffffffffffULL) +
           ((all >> 63) == 1ULL) +
           (min < 0LL) +
           ((min >> 63) == -1LL);
}
