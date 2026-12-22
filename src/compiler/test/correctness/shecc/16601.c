// expect: 42
unsigned long long add_wide(unsigned long long left,
                            unsigned long long right)
{
    return left + right;
}
int main(void)
{
    unsigned long long (*callback)(unsigned long long, unsigned long long) =
        add_wide;
    return callback(0x100000000ULL, 0x100000000ULL) == 0x200000000ULL
               ? 42
               : 1;
}
