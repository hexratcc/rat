// expect: 1
struct flags { unsigned int value : 3; };
int main(void) { return ++(struct flags){0}.value; }
