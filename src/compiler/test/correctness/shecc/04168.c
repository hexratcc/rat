// expect: 2
long long global_min = -9223372036854775808LL;
int main(void) {
    return (global_min < 0LL) + ((global_min >> 63) == -1LL);
}
