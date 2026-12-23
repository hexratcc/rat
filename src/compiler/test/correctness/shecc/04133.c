// expect: 3
int main(void) {
    unsigned long long value = 4294967296ULL;
    unsigned long long pattern = 1311768467463790320ULL;
    return ((value >> 32) == 1ULL) +
           ((pattern >> 32) == 305419896ULL) +
           ((value + 7ULL) == 4294967303ULL);
}
