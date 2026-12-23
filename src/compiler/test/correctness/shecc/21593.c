// expect: 7
int main(void) {
    int value = 1;
    value += 1 ? 6 : 9;
    return value;
}
