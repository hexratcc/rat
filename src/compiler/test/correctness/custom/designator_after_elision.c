// expect: 47444
// A designator ends an elided sub-object, the values after it go on from the named member.
struct S { int a[2]; int b, c; };
struct N { struct { int x, y; } in; int b, c; };
struct S g1 = { 1, .b = 3, 4 };
struct N g2 = { 1, .b = 3, 4 };
int main(void) {
	struct S l1 = { 1, .b = 3, 4 };
	struct S l2 = { 1, .a[0] = 5, 6, 7 };
	struct S l3[2] = { 1, [0].b = 3, 4 };
	return g1.c + l1.c * 10 + g2.c * 100 + l2.b * 1000 + l3[0].c * 10000;
}
