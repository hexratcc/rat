// expect: 2
typedef unsigned char *uchar_pointer;
typedef unsigned short *ushort_pointer;
int main(void) {
    unsigned char bytes[1] = {255};
    unsigned short halves[1] = {65535};
    uchar_pointer byte_ptr = bytes;
    ushort_pointer half_ptr = halves;
    return (byte_ptr[0] / 2 == 127) + (half_ptr[0] / 2 == 32767);
}
