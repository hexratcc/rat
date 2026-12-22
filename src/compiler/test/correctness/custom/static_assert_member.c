// expect: 3
struct S {
	_Static_assert(1, "first");
	int x;
	_Static_assert(sizeof(int) == 4, "between");
	int y;
};
union U {
	int i;
	_Static_assert(1, "last");
};
int main(void) {
	struct S s = {1, 2};
	union U u = {0};
	return s.x + s.y + u.i;
}
