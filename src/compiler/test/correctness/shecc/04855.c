// expect: 2
int main(void) {
    unsigned long long all_bits = ~0ULL;
    return ((all_bits >> 63) == 1ULL) +
           (!0x100000000ULL == 0);
}
