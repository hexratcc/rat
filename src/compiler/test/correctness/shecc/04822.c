// expect: 3
int main(void) {
    unsigned long long high = 0x100000000ULL;
    unsigned long long mask = 0xffffffffffffffffULL;
    return (((1ULL | high) >> 32) == 1ULL) +
           (((high & mask) >> 32) == 1ULL) +
           ((high ^ high) == 0ULL);
}
