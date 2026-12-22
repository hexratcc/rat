// expect: 1
#if '\x0041' == 65
#define HEX_ESCAPE_RESULT 1
#else
#define HEX_ESCAPE_RESULT 0
#endif
int main(void) { return HEX_ESCAPE_RESULT; }
