// expect: 200
int main(void) {
    char *s = (char[]){'A', 'B', 'C', 'D', 'E'};
    return s[0] + s[1] + s[4]; /* 65 + 66 + 69 */
}
