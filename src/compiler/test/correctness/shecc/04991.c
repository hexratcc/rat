// expect: 8
enum { NEGATIVE_ONE = -1 };
long long wide_enum_sum = 0x100000000LL + NEGATIVE_ONE;
long long wide_enum_product = 1LL * NEGATIVE_ONE;
long long wide_unsigned_borrow = 0LL + (2U - 3U);
long long wide_unsigned_carry = 0LL + (0x7fffffffU + 1U) * 2U;
long long wide_mixed_quotient = 0LL + (-2) / 2U;
long long wide_narrow_divisor = 0x100000000LL / (2U - 3U);
long long wide_narrow_truth = 0LL + !(0x80000000U + 0x80000000U);
long long wide_enum_shift = (0LL + NEGATIVE_ONE) >> 1;
int main(void) {
    return (wide_enum_sum == 0xffffffffLL) + (wide_enum_product == -1LL) +
           (wide_unsigned_borrow == 0xffffffffLL) +
           (wide_unsigned_carry == 0LL) +
           (wide_mixed_quotient == 0x7fffffffLL) +
           (wide_narrow_divisor == 1LL) + (wide_narrow_truth == 1LL) +
           (wide_enum_shift == -1LL);
}
