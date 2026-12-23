// expect: 2
unsigned char byte_identity(unsigned char value) { return value; }
unsigned short half_identity(unsigned short value) { return value; }
int main(void) {
    return (byte_identity(255) == 255) + (half_identity(65535) == 65535);
}
