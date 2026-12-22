// expect: 0
int to_ushort(signed char c) { unsigned short s = c; return s; }
int high_word(short s) { unsigned long long x = 8; x |= s; return x >> 32; }
int main(void) {
    signed char c = -3;
    return to_ushort(-108) != 65428 || high_word(c) != -1;
}
