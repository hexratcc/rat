// expect: 1
unsigned long long scale(unsigned long long value, int factor) {
    unsigned long long product = value * factor;
    return product;
}
int main(void) {
    unsigned long long value = 0xffffffffU;
    return (scale(value, 16) >> 32) == 15ULL;
}
