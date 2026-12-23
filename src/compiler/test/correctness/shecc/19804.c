// expect: 0
void bump_half(short *p) { *p = *p + 1; }
int main(void) {
    char big[600];
    short s = 1000;
    big[0] = 1;
    bump_half(&s);
    s = s + 2;
    bump_half(&s);
    return s != 1004 || big[0] != 1;
}
