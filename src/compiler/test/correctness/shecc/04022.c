// expect: 7
int const volatile short unsigned typedef U;
U u = 65535;
int main(void) {
    const volatile const int short auto s = 259;
    int char_ok = 0;
    char unsigned static c = 255;
    char_ok = c == 255;
    return (u == 65535) + (s == 259) * 2 + char_ok * 4;
}
