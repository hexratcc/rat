// expect: 0
long long g = (long long) (0 - 42);
int main(void) {
    static unsigned long long s = (unsigned long long) (2 * -21);
    long long a = (long long) (0 - 42);
    unsigned long long b = (unsigned long long) (-45 - 32);
    long long c = (long long) (35 | -38);
    unsigned long long d = (unsigned long long) (-13 ^ 55);
    unsigned long long e = (unsigned long long) ((22 | -3) >> 28);
    unsigned long long u = (unsigned long long) (0U - 42);
    return a != -42 || b != 0xffffffffffffffb3ULL || c != -5 ||
           d != 0xffffffffffffffc4ULL || e != ~0ULL || g != -42 ||
           s != 0xffffffffffffffd6ULL || u != 0xffffffd6ULL ||
           (long long) (0 - 42) >= 0;
}
