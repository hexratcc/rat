// expect: 61
int is_set(long long a) { if (a) return 1; return 0; }
int is_clear(long long a) { return !a; }
int both(long long a) { return a && 1; }
int either(long long a, long long b) { return b || a; }
int drain(long long a) {
    int r = 0;
    while (a && r < 9) {
        a = a - 0x80000000LL;
        r++;
    }
    return r;
}
int choose(long long a) { return a ? 1 : 0; }
int main(void) {
    long long a = 0x100000000LL;
    return is_set(a) + 2 * is_clear(a) + 4 * both(a) + 8 * either(a, 0) +
           16 * (drain(a) == 2) + 32 * choose(a);
}
