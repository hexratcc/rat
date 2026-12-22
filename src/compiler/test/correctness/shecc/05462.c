// expect: 0
long long pick(long long a, long long b, long long c, long long d, long long e,
               long long f, long long g, int h) {
    long long r = a + b + c + d + e + f;
    for (int i = 0; i < h; i++)
        r += g;
    return r;
}
int main(void) {
    int keep = 77;
    int *p = &keep;
    long long r = pick(1, 2, 3, 4, 5, 6, 0x100000000LL, 2);
    return r != 0x200000015LL || *p != 77;
}
