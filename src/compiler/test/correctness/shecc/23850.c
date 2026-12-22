// expect: 4
#define REUSED_MACRO(value) value
#undef REUSED_MACRO
#define REUSED_MACRO identity
int identity(int value) { return value; }
int main(void) { return REUSED_MACRO(4); }
