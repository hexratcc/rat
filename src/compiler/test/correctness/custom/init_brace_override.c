// expect: 0
// a later braced or string initializer resets its whole subobject
int a, b, c;
struct S {
	char d[3];
	int *p[2];
};
struct T {
	struct S s;
	int e;
};
union U {
	int i;
	char b[4];
};
struct S gs = {.d = {[0] = 3, [2] = 5}, .d = {[0] = 4, [1] = 6}, .p = {&a, &b}, .p = {&c}};
struct S gstr = {.d = "abc", .d = "x"};
struct T gt = {.s = {.d = {1, 2, 3}}, .e = 7, .s.d = {8}};
int main(void) {
	struct S ls = {.d = {[0] = 3, [2] = 5}, .d = {[0] = 4, [1] = 6}, .p = {&a, &b}, .p = {&c}};
	struct S lstr = {.d = "abc", .d = "x"};
	struct T lt = {.s = {.d = {1, 2, 3}}, .e = 7, .s.d = {8}};
	union U lu = {.i = -1, .b = {9}};
	struct S o = {{1, 2, 3}};
	struct T lc = {.s = o, .s.d = {8}};
	int bad = gs.d[2] != 0 || gs.d[0] != 4;
	bad |= (gs.p[1] != 0 || gs.p[0] != &c) << 1;
	bad |= (gstr.d[1] != 0 || gstr.d[2] != 0) << 2;
	bad |= (gt.s.d[1] != 0 || gt.s.d[0] != 8 || gt.e != 7) << 3;
	bad |= (ls.d[2] != 0 || ls.d[0] != 4 || lc.s.d[0] != 8 || lc.s.d[1] != 0) << 4;
	bad |= (ls.p[1] != 0 || ls.p[0] != &c) << 5;
	bad |= (lstr.d[1] != 0 || lstr.d[2] != 0) << 6;
	bad |= (lt.s.d[1] != 0 || lt.s.d[0] != 8 || lt.e != 7 || lu.b[0] != 9 || lu.b[1] != 0) << 7;
	return bad;
}
