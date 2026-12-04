// expect: 2292004
// A GNU range repeats only its own value, the list goes on in the last element.
struct P { int x, y; };
struct P g[] = { [0 ... 2] = 1, 2, 9 };
int main(void) {
	struct P l[3] = { [0 ... 1] = 1, 2 };
	int count = sizeof g / sizeof *g;
	int s = count + g[0].y * 10 + g[1].y * 100 + g[2].y * 1000 + g[3].x * 10000;
	return s + l[1].y * 100000 + l[0].y * 1000000 + (l[0].x + l[1].x + l[2].x) * 1000000;
}
