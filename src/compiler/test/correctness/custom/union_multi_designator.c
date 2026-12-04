// expect: 23
// The last designator of a union initializer wins.
union U { int a; float b; };
union U g = { .a = 1, .b = 2.0f };
int main(void) {
	union U l = { .a = 1, .b = 3.0f };
	return (int)g.b * 10 + (int)l.b;
}
