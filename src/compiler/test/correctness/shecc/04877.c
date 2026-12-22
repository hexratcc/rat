// expect: 5
int main(void) {
    unsigned int high = 0xffffffffU;
    unsigned long long widened_unsigned = (unsigned long long) high;
    long long widened_signed = (long long) -1;
    unsigned long long shifted = (unsigned long long) 1U << 32;
    return ((widened_unsigned >> 32) == 0ULL) +
           ((widened_unsigned >> 31) == 1ULL) +
           (widened_signed == -1LL) +
           ((shifted >> 32) == 1ULL) +
           ((unsigned int) shifted == 0U);
}
