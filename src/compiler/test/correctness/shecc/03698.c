// expect: 0
int shift_not(unsigned char x, long long n) { return (~x) >> (n & 31); }
int shift_xor(int x, int y, unsigned long long n) { return (x ^ y) >> (n & 31); }
unsigned int shift_out(unsigned int x, unsigned int y, long long n) {
    return (x | y) << n;
}
int main(void) {
    return shift_not(0, 15) != -1 || shift_xor(-8, 0, 2) != -2 ||
           shift_out(0x80000000U, 1, 1) != 2;
}
