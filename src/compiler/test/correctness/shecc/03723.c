// expect: 0
unsigned long long mix(unsigned long long a, unsigned long long b,
                       unsigned long long c, unsigned long long d,
                       unsigned long long e, unsigned long long f, int n) {
    unsigned long long w0 = a % 0x7fffffffffffffffULL;
    unsigned long long w1 = b % 0x7fffffffffffffffULL;
    unsigned long long w2 = c % 0x7fffffffffffffffULL;
    unsigned long long w3 = d % 0x7fffffffffffffffULL;
    unsigned long long w4 = e % 0x7fffffffffffffffULL;
    unsigned long long w5 = f % 0x7fffffffffffffffULL;
    unsigned long long w6 = a % 0x7ffffffffffffffeULL;
    int q = 10 % (n | 1);
    return w0 + w1 + w2 + w3 + w4 + w5 + w6 + q;
}
int main(void) {
    unsigned long long k = 0x100000000ULL;
    return mix(k, k, k, k, k, k, 112) != 0x700000000ULL + 10;
}
