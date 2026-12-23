// expect: 4
typedef int T;
int main(void) { enum { T = 3 }; { T: return T + 1; } }
