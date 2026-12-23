// expect: 0
void sink(unsigned long long v) {}
unsigned long long r;
void same_twice(unsigned long long a0, long long a1, unsigned long long a2,
                unsigned long long a3) {
    unsigned long long l0 = 6942535506704294056ULL;
    long long l4 = a0;
    l0 /= l4;
    sink(l0);
    r = 1 ? ((a0 & l0) ^ (l0 & a0)) : 7;
}
int main(void) {
    same_twice(18, 0x7fffffff, 0xf3a9221e0ce272ccULL, 4);
    return r != 0;
}
