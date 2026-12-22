// expect: 3
unsigned long long global_unsuffixed = 0x100000000;
unsigned long long global_all_bits = 0xffffffffffffffff;
long long global_decimal = 2147483648;
int main(void) {
    return ((global_unsuffixed >> 32) == 1ULL) +
           ((global_all_bits >> 63) == 1ULL) +
           (global_decimal == 2147483648LL);
}
