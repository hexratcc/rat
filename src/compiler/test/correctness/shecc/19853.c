// expect: 7
int main(void) {
    unsigned int a = 0, b = 0x80000000U;
    long c = 0, d = 0;
    unsigned e = 1, f = 0xffffffffU;
    return (b >> 31) + 2 * (sizeof(d) == sizeof(long)) + 4 * (f > e);
}
