// expect: 3
unsigned long long wide_unsigned_min_quotient = 0x8000000000000000ULL / -1;
long long wide_protected_min_quotient =
    0 ? (-9223372036854775807LL - 1) / -1 : 1LL;
long long wide_min_quotient_by_uint = (-9223372036854775807LL - 1) / -1U;
int main(void) {
    return (wide_unsigned_min_quotient == 0ULL) +
           (wide_protected_min_quotient == 1LL) +
           (wide_min_quotient_by_uint == -2147483648LL);
}
