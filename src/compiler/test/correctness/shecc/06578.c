// expect: 2
int main(void) {
    unsigned int one = 1U;
    int minus_two = -2;
    int minus_one = -1;
    return ((one + minus_two) >> 31) + (minus_one > one);
}
