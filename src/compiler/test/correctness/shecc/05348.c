// expect: 0
long long wide_ops[] = {1LL << 40, -2, (1LL << 40) | 3, ~(1LL << 40),
                        -(1LL << 40), (1LL << 40) / 3, 0x100000000LL - 1};
int main(void) {
    return wide_ops[0] != 0x10000000000LL || wide_ops[1] != -2 ||
           wide_ops[2] != 0x10000000003LL || wide_ops[3] != -0x10000000001LL ||
           wide_ops[4] != -0x10000000000LL || wide_ops[5] != 0x5555555555LL ||
           wide_ops[6] != 0xffffffffLL;
}
