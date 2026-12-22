// expect: 16
#if 1 || (1 / 0)
#define OR_RESULT 1
#endif
#if 0 && (1 / 0)
#define AND_RESULT 0
#else
#define AND_RESULT 12
#endif
#if 1 ? 3 : (1 / 0)
#define TERNARY_RESULT 3
#endif
int main(void) { return OR_RESULT + AND_RESULT + TERNARY_RESULT; }
