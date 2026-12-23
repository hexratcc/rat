// expect: 4
long long wide_signed_quotient = -2LL / 2U;
long long wide_signed_truncation = -7LL / 2U;
long long wide_signed_remainder = -7LL % 2U;
unsigned long long wide_unsigned_quotient = -2LL / 2ULL;
int main(void) {
    return (wide_signed_quotient == -1LL) +
           (wide_signed_truncation == -3LL) +
           (wide_signed_remainder == -1LL) +
           (wide_unsigned_quotient == 0x7fffffffffffffffULL);
}
