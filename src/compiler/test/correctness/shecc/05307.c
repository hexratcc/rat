// expect: 92
int main(void) {
    long long v[5], d[4];
    unsigned r = 0;
    v[0] = 7LL; v[1] = -7LL; v[2] = 0x123456789LL; v[3] = -0x123456789LL;
    v[4] = 0x7fffffffffffffffLL;
    d[0] = 3LL; d[1] = -3LL; d[2] = 0x10000LL; d[3] = -0x100000001LL;
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 4; j++) {
            long long q = v[i] / d[j], m = v[i] % d[j];
            unsigned long long uq = (unsigned long long)v[i] / (unsigned long long)d[j];
            unsigned long long um = (unsigned long long)v[i] % (unsigned long long)d[j];
            r = r * 33 + (unsigned)q + (unsigned)(q >> 32);
            r = r * 33 + (unsigned)m + (unsigned)(m >> 32);
            r = r * 33 + (unsigned)uq + (unsigned)(uq >> 32);
            r = r * 33 + (unsigned)um + (unsigned)(um >> 32);
        }
    return r % 251;
}
