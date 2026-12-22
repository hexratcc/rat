// expect: 2
long long bump(long long value) { return value + 1LL; }
unsigned long long twice(unsigned long long value) { return value * 2ULL; }
int main(void) {
    long long signed_value = 1LL << 32;
    unsigned long long unsigned_value = 1ULL << 32;
    return ((bump(signed_value) >> 32) == 1LL) +
           ((twice(unsigned_value) >> 33) == 1ULL);
}
