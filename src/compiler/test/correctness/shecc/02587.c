// expect: 31
int main(void) {
    _Bool one = 1;
    _Bool zero = 0;
    unsigned int unsigned_one = 1U;
    return ((one + one) == 2) +
           2 * ((one - zero) == 1) +
           4 * ((one << 3) == 8) +
           8 * ((one + unsigned_one) == 2U) +
           16 * ((zero - one) < 0);
}
