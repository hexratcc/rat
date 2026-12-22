// expect: 2
int main(void) {
    int negative = -1;
    unsigned int divisor = 2U;
    negative /= divisor;
    int quotient = negative;
    negative %= divisor;
    return (quotient == 2147483647U) + (negative == 1U);
}
