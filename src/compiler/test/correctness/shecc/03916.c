// expect: 8
typedef short unsigned int base_first_ushort;
short unsigned int preserve_half(short unsigned int value)
{
    return value;
}
int main(void) {
    short unsigned int half = 65535U;
    char unsigned byte = 255U;
    int signed whole = -1;
    int unsigned short reordered_half = 65535U;
    base_first_ushort typedef_half = 65535U;
    return (sizeof(half) == 2) + (sizeof(byte) == 1) +
           (half == 65535U && byte == 255U && whole < 0) +
           (preserve_half(half) == 65535U) +
           (reordered_half == 65535U) +
           ((short unsigned int)-1 == 65535U) +
           (sizeof(short unsigned int) == 2) +
           (sizeof(typedef_half) == 2 && typedef_half == 65535U);
}
