// expect: 133399
// A range designator keeps the rest of its chain and runs its value once.
struct P { int x, y; };
static int n;
static int f(void) { return ++n; }
struct P g[3] = { [1 ... 2].y = 9 };
int main(void) {
	int m[2][2] = { [0 ... 1][1] = 3 };
	int a[3] = { [0 ... 2] = f() };
	int s = g[0].y + g[1].x + g[1].y + g[2].y * 10;
	return s + m[0][0] + m[0][1] * 100 + m[1][1] * 1000 + (a[0] + a[1] + a[2]) * 10000 + n * 100000;
}
