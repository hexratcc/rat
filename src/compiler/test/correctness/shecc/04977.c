// expect: 4
int main(void) {
    unsigned int high = 0xffffffffU;
    long long one = 1LL;
    return ((high + one) == 4294967296LL) +
           ((high * one) == 4294967295LL) +
           ((-1 + 1ULL) == 0ULL) +
           ((-1 > 1ULL) == 1);
}
