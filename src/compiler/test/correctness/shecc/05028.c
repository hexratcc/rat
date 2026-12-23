// expect: 4
long long wide_char_sum = 0x100000000LL + 'a';
long long wide_char_first = 'a' + 1LL;
long long wide_wchar_product = L'b' * 0x100000000LL;
long long wide_char_condition = '\0' ? 1LL : 0x100000000LL;
int main(void) {
    return (wide_char_sum == 0x100000061LL) + (wide_char_first == 98LL) +
           (wide_wchar_product == 0x6200000000LL) +
           (wide_char_condition == 0x100000000LL);
}
