// expect: 2
// The inlined callee VLA ops get higher ids than the caller VLA after the call.
static void f(int n) { int a[n]; a[0] = 1; }
int main(void) { int n = 4; f(n); int b[n]; b[0] = 2; return b[0]; }
