// expect: 5
#if 0
#ifdef __STDC__
#elif 1
#else
#endif
#elif 1
#define RESULT 5
#else
#define RESULT 0
#endif
int main(void) { return RESULT; }
