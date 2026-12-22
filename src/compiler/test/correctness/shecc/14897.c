// expect: 0
union u { char bytes[2147483644]; int i; };
int main(void) { return sizeof(union u) == 2147483644 ? 0 : 1; }
