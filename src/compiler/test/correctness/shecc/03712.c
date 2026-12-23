// expect: 0
unsigned int borrow_shift(unsigned int a, unsigned int b, unsigned long long n) {
    return (a - b) >> (n & 15);
}
int main(void) {
    return borrow_shift(466218516U, 1243335322U, 3) != 0x1a35c46fU;
}
