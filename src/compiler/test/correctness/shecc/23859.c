// expect: 17
#define TWO() 2
#define ADD(left, right) ((left) + (right))
#if ADD(TWO(), 3) == 5
#define FUNCTION_MACRO_RESULT 17
#else
#define FUNCTION_MACRO_RESULT 0
#endif
int main(void) { return FUNCTION_MACRO_RESULT; }
