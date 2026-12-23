// expect: 0
int three(void) { return 3; }
int main(void) {
    int (*callback)(void) = three;
    int zero = 0;
    return (callback != (0UL - 0UL)) + (callback != (0ULL - 0ULL)) +
               ((1 ? callback : sizeof(int) - sizeof(int))() == 3) !=
               3 ||
           (4000000000U / 3U) != 1333333333U || (0x80000000U >> 31) != 1U ||
           (-1 < 0U) || (-1LL < 0U) != 1 || (-7LL / 2LL) != -3LL ||
           (0xFFFFFFFFFFFFFFFFULL / 3ULL) != 0x5555555555555555ULL ||
           (zero && 1U / (sizeof(int) - sizeof(int)));
}
