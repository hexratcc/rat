// expect: 9
#define ENABLED
#if defined ENABLED && !defined DISABLED
#define RESULT 9
#else
#define RESULT 0
#endif
int main(void) { return RESULT; }
