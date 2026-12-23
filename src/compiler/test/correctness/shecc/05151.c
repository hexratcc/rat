// expect: 0
long long sar(long long v, int n) { return v >> n; }
int main(void) {
    return sar(0x80000000LL, 1) != 0x40000000LL ||
           sar(0x1ffffffffLL, 4) != 0x1fffffffLL ||
           sar(-0x100000000LL, 33) != -1 ||
           sar(-0x80000000LL, 4) != -0x8000000LL;
}
