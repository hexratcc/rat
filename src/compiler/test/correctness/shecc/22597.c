// expect: 2
int main(void) {
    unsigned char byte = 1;
    switch (byte) { case 1: return 2; default: return 0; }
}
