// expect: 1
unsigned int identity(unsigned int value) { return value; }
int main(void) { return identity(4294967295U) >> 31; }
