// expect: 0
unsigned short widen(signed char c) { unsigned short v = c; return v; }
int main(void) {
    signed char c = -17;
    unsigned char u = 255;
    unsigned short v = c;
    unsigned short z = (unsigned short) ((unsigned char) c);
    unsigned short m = (unsigned short) ((signed char) u);
    unsigned char b = (unsigned char) c;
    signed char s = (signed char) u;
    short h = (signed char) u;
    return (unsigned) v != 0xffef || (unsigned) z != 0xef ||
           (m >> 8) != 0xff || (long long) b != 239 || s != -1 || h != -1 ||
           1000 / (unsigned short) ((unsigned char) c) != 4 ||
           (int) widen(c) != 0xffef;
}
