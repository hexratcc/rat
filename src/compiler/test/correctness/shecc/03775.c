// expect: 4
long int identity_long_int(long int value) { return value; }
signed long long int identity_signed_wide(signed long long int value) {
    return value;
}
unsigned long long int identity_unsigned_wide(unsigned long long int value) {
    return value;
}
int main(void) {
    long int narrow = -7L;
    signed long long int negative = -0x100000000LL;
    unsigned long long int positive = 0x100000000ULL;
    return (identity_long_int(narrow) == -7L) +
           (identity_signed_wide(negative) == -0x100000000LL) +
           (identity_unsigned_wide(positive) == 0x100000000ULL) +
           (sizeof(unsigned long long int) == 8);
}
