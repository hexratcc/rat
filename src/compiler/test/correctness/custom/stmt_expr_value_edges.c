// expect: 5116
// passes:
// A labeled last item gives the value, a return inside leaves the caller a block.
int f(int x) { return ({ return x * 3; 4; }); }
int g(int x) {
	int r = ({
		int a = x;
		goto L;
		a = 0;
	L:
		a + 10;
	});
	return r;
}
int h(int x) { return ({ L: x + 1; }); }
int main(void) { return f(2) + g(1) * 10 + h(4) * 1000; }
