// expect: 2235
// A union whose first member is an anonymous struct takes the whole group under brace elision.
union U { struct { int a, b; }; long long l; };
struct W { union U u; int k; };
union U g[] = { 1, 2, 3 };
int main(void) {
	struct W l = { 1, 2, 3 };
	return (int)(sizeof g / sizeof g[0]) * 1000 + g[0].b * 100 + g[1].a * 10 + l.u.b + l.k;
}
