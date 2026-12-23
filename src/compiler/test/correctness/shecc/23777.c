// expect: 14
#if 'A' == 65 && '\n' == 10
#define CHARACTER_RESULT 14
#else
#define CHARACTER_RESULT 0
#endif
int main(void) { return CHARACTER_RESULT; }
