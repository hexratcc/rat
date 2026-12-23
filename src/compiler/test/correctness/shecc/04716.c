// expect: 2
long long global_negated_grouped = -(0x100000000LL + 7LL);
int main(void) {
    return ((global_negated_grouped >> 32) == -2LL) +
           ((unsigned int) global_negated_grouped == 0xfffffff9U);
}
