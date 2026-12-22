// expect: 1
int main(void) {
    unsigned long long value = 0ULL;
    value += -1;
    return value == 0xffffffffffffffffULL;
}
