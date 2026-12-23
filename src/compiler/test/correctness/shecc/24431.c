// expect: 1
#define ID(x) x
#line ID(120)
int main(void) { return __LINE__ == 120; }
