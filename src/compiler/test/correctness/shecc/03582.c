// expect: 2
int main(void) {
    unsigned char byte = 255U;
    unsigned short half = 65535U;
    byte++;
    half++;
    return (byte == 0U) + (half == 0U);
}
