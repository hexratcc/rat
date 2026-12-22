// expect: 3
#define PREPROCESSOR_WIDE_CHARACTER L'C'
#if L'A' == 65 && L'\x42' == 66 && PREPROCESSOR_WIDE_CHARACTER == 67
#define WIDE_CHARACTER_RESULT 3
#else
#define WIDE_CHARACTER_RESULT 0
#endif
int main(void) { return WIDE_CHARACTER_RESULT; }
