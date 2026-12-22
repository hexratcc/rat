// expect: 2
typedef long unsigned long reordered_unsigned_wide;
typedef const long long signed_wide_const;
int main(void) {
    reordered_unsigned_wide value = 1ULL << 32;
    signed_wide_const negative = -1LL;
    return ((value >> 32) == 1ULL) + (negative < 0LL);
}
