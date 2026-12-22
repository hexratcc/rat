// expect: 2
int main(void) {
    unsigned char bytes[1] = {255};
    unsigned short halves[1] = {65535};
    bytes[0] /= 2;
    halves[0] /= 2;
    return (bytes[0] == 127) + (halves[0] == 32767);
}
