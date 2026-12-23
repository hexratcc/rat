// expect: 15
#define OBJECT_MACRO identity
int identity(int value) { return value; }
int main(void) { return OBJECT_MACRO(15); }
