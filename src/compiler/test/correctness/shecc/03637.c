// expect: 0
int main(void) {
    unsigned long long flipped = (unsigned long long) (~4294967294U);
    unsigned long long negated = (unsigned long long) (-9U);
    unsigned long long grouped = (unsigned long long) -(9U);
    long long signed_flip = (long long) (~5);
    return flipped != 1 || negated != 0xfffffff7ULL ||
           grouped != 0xfffffff7ULL || signed_flip != -6;
}
