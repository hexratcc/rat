// expect: 1
int main() {
    char *s = "\x0041";
    return s[0] == 'A' && s[1] == 0;
}
