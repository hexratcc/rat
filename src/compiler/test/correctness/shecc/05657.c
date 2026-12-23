// expect: 0
int main(void) {
    unsigned char byte = 255;
    unsigned short half = 65535;
    byte++;
    half++;
    return byte + half;
}
