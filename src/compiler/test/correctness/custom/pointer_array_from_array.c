// expect: 823721
// An array value decays into a pointer element under brace elision.
static int a[3] = { 1, 2, 3 };
struct S { int* p[2]; int n; };
struct S g = { a, a + 1, 7 };
int main(void) {
	int* m[2][2] = { a, a + 2, a, a };
	struct S l = { a + 1, a, 8 };
	return *g.p[0] + *g.p[1] * 10 + g.n * 100 + *m[0][1] * 1000 + *l.p[0] * 10000 + l.n * 100000;
}
