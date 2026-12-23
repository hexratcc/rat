// expect: 2
int main(void) {
    unsigned int one = 1U;
    return ((~one) >> 31) + ((1 ? one - 2 : -1) >> 31);
}
