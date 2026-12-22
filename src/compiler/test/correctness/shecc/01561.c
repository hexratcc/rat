// expect: 0
int static_unsigned_initializer(void) {
    enum { local_unsigned_shift_count = 1 };
    static unsigned int value = 0xffffffff >> local_unsigned_shift_count;
    return value != 2147483647U;
}
int main(void) { return static_unsigned_initializer(); }
