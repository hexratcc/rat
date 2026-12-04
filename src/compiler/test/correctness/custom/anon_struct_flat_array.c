// expect: 1234
// Brace elision fills every member of an anonymous struct.
struct E { struct { int a, b; }; int c; };
struct E g[] = { 1, 2, 3, 4 };
int main(void) {
	struct E l[] = { 1, 2, 3, 4 };
	int s = g[0].a * 1000 + g[0].b * 100 + g[0].c * 10 + g[1].a;
	return s == l[0].a * 1000 + l[0].b * 100 + l[0].c * 10 + l[1].a ? s : 0;
}
