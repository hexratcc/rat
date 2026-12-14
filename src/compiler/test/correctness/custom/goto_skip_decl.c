// expect: 7
// A goto skips the initializer of x, which is read after the label.
static int f(int n) {
	goto l;
	{
		int x = 3;
	l:
		if(n)
			x = n;
		return x;
	}
}

int main(void) { return f(7); }
