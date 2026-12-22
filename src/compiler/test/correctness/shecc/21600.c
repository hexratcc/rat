// expect: 6
int main(void) {
    int value = 7;
    value ^= 0 ? 1 : 1;
    return value;
}
