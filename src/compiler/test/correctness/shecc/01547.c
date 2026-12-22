// expect: 0
enum { global_unsigned_shift_count = 1 };
unsigned int global_unsigned_shift = 0xffffffff >> 31;
int global_unsigned_compare = 0xffffffff > -1;
unsigned int global_unsigned_quotient = 0xffffffff / 2;
unsigned int global_unsigned_enum_shift =
    0xffffffff >> global_unsigned_shift_count;
int main(void) {
    return global_unsigned_shift != 1U || global_unsigned_compare ||
           global_unsigned_quotient != 2147483647U ||
           global_unsigned_enum_shift != 2147483647U;
}
