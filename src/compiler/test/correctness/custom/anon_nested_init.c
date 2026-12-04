// expect: 73312
// Brace elision and designators reach members of nested anonymous groups.
struct S { union { struct { int a, b; }; int c; }; int d; };
struct D { struct { int a; union { int b; float f; }; int c; }; int d; };
struct E { int h; union { struct { int a, b; }; struct { int c, d, e; }; }; int t; };
struct S g1 = { 1, 2 };
struct S g2 = { .a = 1, 2 };
struct D g3 = { 1, 2, 3, 4 };
struct E g4 = { 9, .d = 4, 5, 6 };
int main(void) {
	struct S l1 = { 1, 2, 3 };
	struct E l2 = { 9, 1, 2, 3 };
	int s = g1.a + g1.b * 10 + g1.d * 100;
	s += g2.a + g2.b * 10 + g2.d * 100;
	s += g3.a + g3.b * 10 + g3.c * 100 + g3.d * 1000;
	s += g4.h + g4.c * 10 + g4.d * 100 + g4.e * 1000 + g4.t * 10000;
	s += l1.a + l1.b * 10 + l1.d * 100;
	s += l2.h + l2.a * 10 + l2.b * 100 + l2.t * 1000;
	return s;
}
