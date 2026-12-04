// expect: 78
// A union member of struct type initialized from a struct value copies it.
struct P { int x, y; };
union A { struct P p; int z; };
int main(void) {
	struct P q = { 7, 8 };
	union A u = { q };
	return u.p.x * 10 + u.p.y;
}
