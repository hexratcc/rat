// expect: 0
int main(void) {
    return sizeof(2147483648U) != sizeof(unsigned int) ||
           0xffffffff > -1 || (0xffffffff >> 31) != 1;
}
