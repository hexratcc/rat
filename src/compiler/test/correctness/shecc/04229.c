// expect: 8
unsigned long long ternary_wide_true = 1 ? 0x100000000ULL : 1U;
unsigned long long ternary_wide_false = 0 ? 0x100000000ULL : 1U;
unsigned long long ternary_signed_rank =
    -1LL < 1U ? 0x100000000ULL : 1U;
unsigned long long ternary_signed_value =
    0xffffffffU > -1LL ? 0x100000000ULL : 1U;
unsigned long long ternary_unsigned_rank =
    0ULL < -1LL ? 0x100000000ULL : 1U;
unsigned long long ternary_signed_word =
    -1 < 0 ? 0x100000000ULL : 1U;
int main(void) {
    return ((ternary_wide_true >> 32) == 1ULL) +
           ((unsigned int)ternary_wide_true == 0U) +
           ((ternary_wide_false >> 32) == 0ULL) +
           ((unsigned int)ternary_wide_false == 1U) +
           ((ternary_signed_rank >> 32) == 1ULL) +
           ((ternary_signed_value >> 32) == 1ULL) +
           ((ternary_unsigned_rank >> 32) == 1ULL) +
           ((ternary_signed_word >> 32) == 1ULL);
}
