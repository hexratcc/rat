// expect: 0
int main(void) {
    long long flag = 0xafc6260dLL;
    unsigned long long other = 0xffffffffULL;
    unsigned long long picked =
        ((unsigned long long)flag ? 0x227044f500000000ULL : 0) ? 0 : other;
    return picked != 0;
}
