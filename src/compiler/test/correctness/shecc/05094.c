// expect: 0
long long countdown(long long a) {
    int r = 0;
    while (r < 3) {
        a = a - 0x80000000LL;
        r++;
    }
    return a;
}
int main(void) { return countdown(0x100000000LL) != -0x80000000LL; }
