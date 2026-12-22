// expect: 2
typedef long long signed_wide;
typedef unsigned long long unsigned_wide;
int main(void) {
    signed_wide signed_value = -1LL;
    unsigned_wide unsigned_value = 1ULL << 32;
    return (signed_value < 0LL) + ((unsigned_value >> 32) == 1ULL);
}
