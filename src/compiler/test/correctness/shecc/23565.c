// expect: 7
#define A
#define C
#if defined(A) || defined(B) || defined(C)
#define RESULT 7
#else
#define RESULT 0
#endif
int main(void) { return RESULT; }
