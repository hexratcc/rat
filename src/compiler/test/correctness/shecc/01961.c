// expect: 3
enum { wide_a = L'A' };
static int wide_b = L'\x42';
int main(void) { return (wide_a == 65) + (wide_b == 66) + (L'C' == 67); }
