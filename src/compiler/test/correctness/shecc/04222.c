// expect: 2
unsigned long long global_sum = 0x100000000ULL + 7ULL;
int main(void) {
    return ((global_sum >> 32) == 1ULL) +
           ((global_sum - 7ULL) == 0x100000000ULL);
}
