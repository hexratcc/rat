// expect: 0
#if L'\x1234' != 0x1234 || L'\777' != 0777
#error wide escape preprocessing value is incorrect
#endif
enum { wide_hex = L'\x1234' };
int global_hex = L'\x12345678';
int global_units[] = {L'\777', L'\x7fffffff'};
int main(void)
{
    int local = L'\x1234';
    int units[] = L"\x1234\777";

    switch (local) {
    case L'\x1234':
        break;
    default:
        return 1;
    }
    return wide_hex != 0x1234 || global_hex != 0x12345678 ||
           global_units[0] != 0777 || global_units[1] != 0x7fffffff ||
           units[0] != L'\x1234' || units[1] != L'\777';
}
