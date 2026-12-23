// expect: 0
enum { wide_ucn = L'\u00e9' };
int main(void) { return wide_ucn != 0xe9 || L'\u00e9' != 0xe9; }
