// expect: 0
int main(void) {
    unsigned short half = 0xfffe;
    unsigned short wide = 0xfffffffeULL;
    unsigned char byte = 0xfe;
    return (int) half != 65534 || (int) wide != 65534 || (int) byte != 254;
}
