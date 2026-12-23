// expect: 3
int shift_cast(unsigned int value) { return ((int) value >> 1) == -1; }
int widen_cast(unsigned int value) { int s = (int) value; return (s >> 4) == -1; }
int main(void) { return shift_cast(0xffffffffU) + 2 * widen_cast(0xfffffff0U); }
