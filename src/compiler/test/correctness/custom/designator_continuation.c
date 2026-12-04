// expect: 768140
// Values after a designator that leads into a sub-object continue inside it.
struct P { int x, y; };
struct T { struct P s; int z; };
union V { int a[3]; long l; };
union Q { struct P s; int i; };
struct T g1 = { .s.x = 3, 4, 5 };
struct P g2[2] = { [0].x = 5, 6, 7 };
int main(void) {
	union V l1 = { .a[1] = 5, 6 };
	union Q l2 = { .s.x = 1, .s.y = 2 };
	int m[2][3] = { [0][1] = 1, 2, 3, 4 };
	int s = g1.s.x + g1.s.y * 10 + g1.z * 100;
	s += g2[0].x * 1000 + g2[0].y * 10000 + g2[1].x * 100000;
	s += l1.a[1] + l1.a[2] * 10 + l2.s.x * 100 + l2.s.y * 1000;
	s += m[0][2] + m[1][0] * 10 + m[1][1] * 100;
	return s;
}
