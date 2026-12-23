// expect: 0
int main(void) {
    int value = -4;
    volatile unsigned int count = 1;
    return (value >> count) != -2;
}
