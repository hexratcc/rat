// expect: 0
int order(long long a, long long b) {
    return (a < b) + 2 * (a <= b) + 4 * (a > b) + 8 * (a >= b) +
           16 * (a == b) + 32 * (a != b);
}
int uorder(unsigned long long a, unsigned long long b) {
    return (a < b) + 2 * (a <= b) + 4 * (a > b) + 8 * (a >= b) +
           16 * (a == b) + 32 * (a != b);
}
int main(void) {
    return order(0, 0x80000000LL) != 35 || order(0x80000000LL, 0) != 44 ||
           order(-1, 0) != 35 || order(0x100000000LL, 0xffffffffLL) != 44 ||
           order(-0x80000000LL, 1) != 35 || order(7, 7) != 26 ||
           uorder(0, 0x80000000ULL) != 35 || uorder(~0ULL, 1) != 44 ||
           uorder(0x100000000ULL, 0xffffffffULL) != 44;
}
