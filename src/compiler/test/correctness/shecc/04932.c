// expect: 4
int main(void) {
    long long signed_value = 1LL << 33;
    unsigned long long unsigned_value = 1ULL << 33;
    return (((signed_value / 2LL) >> 32) == 1LL) +
           ((signed_value % 3LL) == 2LL) +
           (((unsigned_value / 2ULL) >> 32) == 1ULL) +
           ((unsigned_value % 3ULL) == 2ULL);
}
