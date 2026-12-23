// expect: 0
struct wide_record { int a; long long b; int c; unsigned long long d[2]; };
struct wide_record wide_global = {1, 0x1122334455667788LL, 3,
                                  {0x100000000ULL, 9}};
long long wide_static(int i) {
    static long long table[3] = {0x100000001LL, -0x200000000LL, 5};
    return table[i];
}
int main(void) {
    return wide_global.a != 1 || wide_global.b != 0x1122334455667788LL ||
           wide_global.c != 3 || wide_global.d[0] != 0x100000000ULL ||
           wide_global.d[1] != 9 || wide_static(0) != 0x100000001LL ||
           wide_static(1) != -0x200000000LL || wide_static(2) != 5;
}
