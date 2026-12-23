// expect: 1024
unsigned uid(unsigned x) { return x; }
int iid(int x) { return x; }
int main(void) {
    unsigned u = uid(0xffffffffU);
    unsigned one = uid(1U);
    unsigned top = uid(0x80000000U);
    int s = iid(-1);
    int fails = 0;
    if (~u)
        fails = fails + 1;
    if ((~u) ? 1 : 0)
        fails = fails + 2;
    if (!(~u) != 1)
        fails = fails + 4;
    if (u + one)
        fails = fails + 8;
    if (top - top)
        fails = fails + 16;
    if (top * uid(2U))
        fails = fails + 32;
    if (top << uid(1U))
        fails = fails + 64;
    if ((~u) & u)
        fails = fails + 128;
    if ((~u) | (u + one))
        fails = fails + 256;
    if (u ^ uid(0xffffffffU))
        fails = fails + 512;
    if (~s + 1)
        fails = fails + 1024;
    if ((iid(3) - iid(3)) ? 1 : 0)
        fails = fails + 2048;
    if (!(iid(0) * iid(5)) != 1)
        fails = fails + 4096;
    if (((u + one) >> uid(1U)) != 0)
        fails = fails + 8192;
    if (((iid(-8) + iid(0)) >> 1) != -4)
        fails = fails + 16384;
    return fails;
}
