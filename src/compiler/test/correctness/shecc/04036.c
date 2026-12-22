// expect: 4
int main(void) {
    long long decimal = 4294967296;
    long long hexadecimal = 0x100000000;
    unsigned long long all_bits = 0xffffffffffffffff;
    return ((decimal >> 32) == 1LL) +
           ((hexadecimal >> 32) == 1LL) +
           ((all_bits >> 63) == 1ULL) +
           (all_bits > 0ULL);
}
