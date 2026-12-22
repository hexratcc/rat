// expect: 2
unsigned long long global_precedence =
    0x100000000ULL + 3ULL * 4ULL - 5ULL;
int main(void) {
    return ((global_precedence >> 32) == 1ULL) +
           ((unsigned int)global_precedence == 7U);
}
