// expect: 0
long long g = 0x123456789LL;
int f(long long a0, long long a1, unsigned int a2, long long a3) {
    return a0 != 0x123456789LL || a1 != 0x123456789LL || a2 != 0x89f20000U ||
           a3 != 0x25085689f936b9a0LL;
}
int main(void) { return f(g, g, 0x89f20000U, 0x25085689f936b9a0LL); }
