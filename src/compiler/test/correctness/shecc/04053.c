// expect: 4
int main(void) {
    return (sizeof(2147483647) == 4) +
           (sizeof(2147483648) == 8) +
           (sizeof(0xffffffff) == 4) +
           (sizeof(0x100000000) == 8);
}
