// expect: 1
int main(void) {
    unsigned long long value = 0xffffffffU;
    value = value * 16 + 0;
    return (value >> 32) == 15ULL;
}
