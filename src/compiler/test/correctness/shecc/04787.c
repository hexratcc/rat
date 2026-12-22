// expect: 2
unsigned int global_octal_max = 037777777777;
unsigned long long global_octal_wide = 040000000000;
int main(void) {
    return (global_octal_max >> 31) +
           ((global_octal_wide >> 32) == 1ULL);
}
