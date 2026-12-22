// expect: 42
int main(void) {
    char bytes[4];
    short halves[4];
    int i;
    for (i = 0; i < 4; i++) {
        bytes[i] = -1 - i;
        halves[i] = -1000 - i;
    }
    for (i = 0; i < 4; i++) {
        if (bytes[i] != -1 - i)
            return 1;
        if (halves[i] != -1000 - i)
            return 2;
    }
    return 42;
}
