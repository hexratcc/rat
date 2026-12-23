// expect: 2
unsigned long long global_nested_grouped =
    (0x100000000ULL + (3ULL * 4ULL)) - 5ULL;
int main(void) {
    return ((global_nested_grouped >> 32) == 1ULL) +
           ((unsigned int)global_nested_grouped == 7U);
}
