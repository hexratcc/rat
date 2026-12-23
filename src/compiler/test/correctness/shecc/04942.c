// expect: 2
long long eighth(long long a, long long b, long long c, long long d,
                 long long e, long long f, long long g, long long h) {
    return h;
}
unsigned long long ueighth(unsigned long long a, unsigned long long b,
                            unsigned long long c, unsigned long long d,
                            unsigned long long e, unsigned long long f,
                            unsigned long long g, unsigned long long h) {
    return h;
}
int main(void) {
    long long signed_value = 1LL << 32;
    unsigned long long unsigned_value = 1ULL << 32;
    return ((eighth(1LL, 2LL, 3LL, 4LL, 5LL, 6LL, 7LL, signed_value) >> 32) == 1LL) +
           ((ueighth(1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, unsigned_value) >> 32) == 1ULL);
}
