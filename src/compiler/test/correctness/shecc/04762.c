// expect: 2
long long global_negative_wide = -0x100000000LL;
int main(void) {
    return ((global_negative_wide >> 32) == -1LL) +
           ((unsigned int)global_negative_wide == 0U);
}
