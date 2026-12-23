// expect: 0
long long total(long long a, long long b, long long c) {
    long long s = 0;
    for (int i = 0; i < 3; i++) {
        long long v = (i == 0 ? a : i == 1 ? b : c) * 1;
        s = s + v;
    }
    return s;
}
int main(void) { return total(0, 0x100000000LL, -1) != 0xffffffffLL; }
