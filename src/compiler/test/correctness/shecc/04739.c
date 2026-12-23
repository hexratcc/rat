// expect: 6
long long global_promoted_complement = ~(unsigned char) 0;
long long global_promoted_negation = -(unsigned short) 5;
long long global_promoted_shift = ~((unsigned char) 1 << 1);
long long global_promoted_shift_neg = -((unsigned short) 1 << 1);
int main(void) {
    static long long promoted_static = ~(unsigned char) 0;
    static long long promoted_static_shift = ~(unsigned short) 0 >> 1;
    return (global_promoted_complement == -1LL) +
           (global_promoted_negation == -5LL) +
           (global_promoted_shift == -3LL) +
           (global_promoted_shift_neg == -2LL) +
           (promoted_static == -1LL) + (promoted_static_shift == -1LL);
}
