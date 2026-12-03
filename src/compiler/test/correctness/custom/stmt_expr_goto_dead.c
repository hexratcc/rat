// expect: 41
// passes:
// A label in dead code of a statement expression still gets reached by goto.
int f(int x) {
	return ({
		int q = 1;
		goto L;
		q = 2;
		while (x-- > 0) {
		L:
			q += 10;
		}
		q;
	});
}
int main(void) { return f(3); }
