// expect: 2
int main(void) {
    unsigned char byte = 255;
    unsigned short half = 65535;
    byte /= 2;
    half /= 2;
    return (byte == 127) + (half == 32767);
}
