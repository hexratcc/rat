// expect: 4
struct flags { unsigned int value : 3; };
int main(void) { struct flags flags = {1}; return sizeof(+flags.value); }
