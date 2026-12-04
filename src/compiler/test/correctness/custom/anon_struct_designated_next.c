// expect: 1344
// After a designator into an anonymous struct, the next value goes to its next member.
// In an anonymous union it goes past the group.
struct S { struct { int a, b; }; int c; };
struct T { union { int x, y; }; int c; };
struct N { struct { union { int a; float f; }; int b; }; int c; };
struct S g = { .a = 6, 7 };
int main(void) {
	struct S l = { .a = 6, 7 };
	struct T t = { .x = 1, 2 };
	struct N n = { .a = 1, 2 };
	return (g.a * 100 + g.b * 10 + g.c) + (l.a * 100 + l.b * 10 + l.c) + t.c + n.b;
}
