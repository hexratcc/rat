// expect: 4
unsigned long long global_wide_complement = ~0ULL;
long long global_wide_double_negation = -(~0LL);
unsigned long long global_wide_unary_plus = +0x100000000ULL;
unsigned long long global_wide_logical_not = !0ULL;
int main(void) {
    return (global_wide_complement == 0xffffffffffffffffULL) +
           (global_wide_double_negation == 1LL) +
           (global_wide_unary_plus == 0x100000000ULL) +
           (global_wide_logical_not == 1ULL);
}
