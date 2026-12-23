// expect: 1
int main(void) {
    unsigned long long maximum = 0xffffffffffffffffULL;
    return maximum + 1ULL == 0ULL;
}
