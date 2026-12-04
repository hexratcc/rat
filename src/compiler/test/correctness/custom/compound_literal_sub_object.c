// expect: 321
// A compound literal of a member type initializes that member, not the whole outer struct.
struct P { int x, y; };
struct Q { struct P a; int c; };
int main(void) {
	struct Q l[2] = { (struct P){ 1, 2 }, 3 };
	return l[0].a.x + l[0].a.y * 10 + l[0].c * 100 + l[1].a.x * 1000;
}
