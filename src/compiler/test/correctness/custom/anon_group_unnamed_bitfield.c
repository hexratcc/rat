// expect: 43765
// An anonymous group that starts with an unnamed bitfield keeps its member offsets.
struct S { struct { int : 32; int a; }; int b; };
struct T { int x; struct { char : 8; char c; }; };
struct S g = { .a = 5, 6 };
struct T h = { .c = 7 };
int main(void) {
	struct S l = { .a = 3, 4 };
	return g.a + g.b * 10 + h.c * 100 + l.a * 1000 + l.b * 10000;
}
