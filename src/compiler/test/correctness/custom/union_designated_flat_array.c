// expect: 246
// A designated union member takes the brace-less values after it.
union U { int a[3]; };
union U g = { .a = 1, 2, 3 };
int main(void) {
	union U l = { .a = 1, 2, 3 };
	return (g.a[0] * 100 + g.a[1] * 10 + g.a[2]) + (l.a[0] * 100 + l.a[1] * 10 + l.a[2]);
}
