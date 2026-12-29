// expect: 1131
// A brace initializer of a mixed-type struct uses the padded member offsets.
struct M { char a; int b; char c; };
int main(void) {
	struct M m = {65, 1000, 66};
	return m.a + m.b + m.c;
}
