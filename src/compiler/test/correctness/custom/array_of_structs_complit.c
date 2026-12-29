// expect: 10
// A compound literal (C99 6.5.2.5) of array-of-struct type decays to a pointer to its
// first element. Each brace group initializes one element.
struct P { int x, y; };
int main(void) {
	struct P *p = (struct P[]){ {1, 2}, {3, 4}, {5, 6} };
	return p[0].x + p[1].y + p[2].x; // 1 + 4 + 5 = 10
}
