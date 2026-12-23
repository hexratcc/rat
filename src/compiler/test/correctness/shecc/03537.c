// expect: 1
int main(void) {
    unsigned int bits = 2147483647;
    bits = bits + bits + 1;
    return bits / 2 == 2147483647;
}
