// expect: 2
unsigned long long global_parenthesized = (0x100000000ULL + 7ULL);
int main(void) {
    return ((global_parenthesized >> 32) == 1ULL) +
           ((unsigned int)global_parenthesized == 7U);
}
