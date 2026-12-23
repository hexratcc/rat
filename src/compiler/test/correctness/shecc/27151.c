// expect: 6
int main(void) {
    short *s = (short[]){1, 2, 3, 4, 5};
    return s[0] + s[4];
}
