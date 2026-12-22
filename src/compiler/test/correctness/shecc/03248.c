// expect: 4
int main(void) {
    char *s = "\u00a9\u20ac\U0001f600";
    return ((unsigned char)s[0] == 0xc2) + ((unsigned char)s[1] == 0xa9) +
           ((unsigned char)s[2] == 0xe2) + ((unsigned char)s[5] == 0xf0);
}
