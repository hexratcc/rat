// expect: 195
// The caller VLA b stays allocated across the inlined callee VLA scope.
static int f(int n) { int a[n]; a[0] = n; a[n - 1] = 5; return a[0] + a[n - 1]; }
int main(void) {
	int n = 4;
	int b[n];
	b[0] = 2;
	b[n - 1] = 3;
	int r = f(n);
	int c[n];
	c[0] = 100;
	return b[0] + b[n - 1] + r * 10 + c[0];
}
