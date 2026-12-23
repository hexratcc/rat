// expect: 2
unsigned long long global_unsigned_negative_wide = -0x100000000LL;
int main(void) {
    return ((global_unsigned_negative_wide >> 32) == 0xffffffffULL) +
           ((unsigned int)global_unsigned_negative_wide == 0U);
}
