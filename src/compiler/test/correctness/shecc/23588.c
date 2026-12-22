// expect: 11
#if ((1 << 2) == 4) && (5 % 3 == 2) && !defined UNKNOWN && (0 ? 0 : 1)
#define RESULT 11
#else
#define RESULT 0
#endif
int main(void) { return RESULT; }
