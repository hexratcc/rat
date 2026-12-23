// expect: 2
unsigned long long global_wide_late = (3 + 0x100000000ULL) * 2ULL;
int main(void) {
    return ((global_wide_late >> 32) == 2ULL) +
           ((unsigned int)global_wide_late == 6U);
}
