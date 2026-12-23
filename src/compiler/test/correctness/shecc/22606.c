// expect: 0
int wide(long long x) {
    switch (x) {
    case -2: return 1;
    case 1 ? 0x200000000LL : 3: return 2;
    case (0x100000000LL << 1) + 1: return 3;
    case 0xffffffffU: return 4;
    case -0x7fffffffffffffffLL - 1: return 6;
    default: return 5;
    }
}
int narrow(unsigned x) {
    switch (x) {
    case 0x100000002LL: return 1;
    default: return 2;
    }
}
int main(void) {
    if (wide(-2) != 1 || wide(0x200000000LL) != 2 || wide(0x200000001LL) != 3)
        return 1;
    if (wide(0xffffffffLL) != 4 || wide(-1) != 5 || wide(1) != 5)
        return 2;
    if (wide(-0x7fffffffffffffffLL - 1) != 6 || wide(0x100000002LL) != 5)
        return 3;
    return narrow(2) != 1 || narrow(0x100000002LL) != 1;
}
