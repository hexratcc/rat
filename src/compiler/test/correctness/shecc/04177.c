// expect: 0
typedef long long cast_wide_t;
typedef unsigned char cast_byte_t;
enum { cast_negative = -1 };
long long cast_sum = (long long)0x100000000LL + 1;
unsigned long long cast_shift = (unsigned long long)1LL << 40;
long long cast_grouped = (long long)(0x100000000LL + 1);
cast_wide_t cast_typedef_shift = (cast_wide_t)1 << 40;
long long cast_sign_extended = (long long)(int)0xffffffffU;
_Bool cast_bool = (_Bool)0x100000000LL;
cast_byte_t cast_byte = (cast_byte_t)cast_negative;
int cast_leading = (int)3 + (char)300;
int main(void)
{
    return cast_sum != 0x100000001LL || cast_shift != 0x10000000000ULL ||
           cast_grouped != 0x100000001LL ||
           cast_typedef_shift != 0x10000000000LL ||
           cast_sign_extended != -1LL || cast_bool != 1 ||
           cast_byte != 255 || cast_leading != 47;
}
