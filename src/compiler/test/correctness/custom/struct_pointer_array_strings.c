// expect: 202
// Strings in a brace-less pointer array member are pointers, not char arrays.
struct S { const char* n[2]; int k; };
struct S g = { "a", "b", 3 };
int main(void) {
	struct S l = { "a", "b", 3 };
	return g.n[1][0] + g.k + l.n[1][0] + l.k;
}
