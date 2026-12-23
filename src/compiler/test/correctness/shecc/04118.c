// expect: 3
int main(void) {
    return (sizeof(1LL) == 8) + ((1LL << 32) != 0) +
           (((1ULL << 32) >> 32) == 1U);
}
