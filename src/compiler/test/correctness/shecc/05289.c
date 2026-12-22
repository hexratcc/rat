// expect: 0
int main(void) {
    int i = -1;
    unsigned u = 1;
    long long l = -2;
    long long cell = 5;
    long long *p = &cell;
    unsigned long long q = 0x300000000ULL;
    int small;
    *p = i;
    small = (int)(q / 3);
    return !(l < u) || (l + u) != -1 || cell != -1 ||
           small != 0 || (u << 31) != 0x80000000U;
}
