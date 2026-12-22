// expect: 0
unsigned long long wide_scalar;
unsigned long long wide_narrow_init = 1 ? 7U : 1U;
long long wide_negative_init = 1 ? -7 : 1;
void set(void) { wide_scalar = 0x100000001ULL; }
int main(void) {
    set();
    return wide_scalar != 0x100000001ULL || wide_narrow_init != 7 ||
           wide_negative_init != -7;
}
