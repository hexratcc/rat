// expect: 2
int main(void) {
    unsigned char bytes[1] = {255};
    unsigned short halves[1] = {65535};
    return (bytes[0] / 2 == 127) + (halves[0] / 2 == 32767);
}
