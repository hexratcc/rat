// expect: 204
// A brace-less array member stops at the next designator.
struct S { int a[3]; int b; };
struct S g = { 1, .b = 2 };
int main(void) {
	struct S l = { 1, .b = 2 };
	return (g.a[0] * 100 + g.a[1] * 10 + g.b) + (l.a[0] * 100 + l.a[1] * 10 + l.b);
}
