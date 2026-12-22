// expect: 2
unsigned long long global_grouped_outer = (0x100000000ULL + 7ULL) * 2ULL;
int main(void) {
    return ((global_grouped_outer >> 32) == 2ULL) +
           ((unsigned int)global_grouped_outer == 14U);
}
