// expect: 0
int main(void) {
    signed char signed_byte = -1;
    unsigned char unsigned_byte = 255;
    short signed_short = -2;
    unsigned short unsigned_short = 65535;
    unsigned int unsigned_int = 1;
    long signed_long = -1;
    unsigned long unsigned_long = 1;
    return signed_byte + unsigned_byte != 254 ||
           signed_short + unsigned_short != 65533 ||
           signed_byte < unsigned_int || signed_long < unsigned_long;
}
