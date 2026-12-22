// expect: 0
int main(void) { return sizeof L'\u00e9' != sizeof(int); }
