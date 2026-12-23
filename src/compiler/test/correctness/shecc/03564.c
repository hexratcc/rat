// expect: 2
int main(void) {
    return (0xffffffff >> 31) + (-2147483648 < 0);
}
