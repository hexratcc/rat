// expect: 2
int main(void) {
    int negative = -1;
    unsigned int divisor = 2U;
    return (negative / divisor == 2147483647U) +
           (negative % divisor == 1U);
}
