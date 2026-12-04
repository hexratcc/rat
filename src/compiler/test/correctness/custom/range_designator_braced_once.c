// expect: 4422121
// A GNU range with a braced value runs it once, and a range may follow another designator.
struct P { int a, b; };
struct S { int x[3]; int y; };
static int n;
static int f(void) { return ++n; }
struct S g = { .x[0 ... 2] = 1, 2 };
int main(void) {
	struct P a[3] = { [0 ... 2] = { f(), f() } };
	int m[2][3] = { [1][0 ... 2] = 4 };
	int s = a[0].a + a[0].b * 10 + a[2].a * 100 + a[2].b * 1000 + n * 10000;
	return s + (g.x[0] + g.x[2] + g.y) * 100000 + m[1][2] * 1000000;
}
