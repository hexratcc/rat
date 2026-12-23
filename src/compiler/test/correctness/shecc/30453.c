// expect: 0
enum { A = 1 ? 5 : 1 / 0, B = 0 ? 1 % 0 : 7, C = 0 ? 1 << 40 : 3 };
int main(void) { return A + B + C - 15; }
