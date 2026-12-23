// expect: 0
enum { A = 1 || (2147483647 + 1), B = 0 && (2147483647 * 2) };
int main(void) { return A + B - 1; }
