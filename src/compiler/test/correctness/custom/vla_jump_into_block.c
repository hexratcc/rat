// expect: 0
// A jump can enter a block past its start but before its VLA.

int byCase(int kind, int n) {
	switch(kind) {
	default: return 2;
	case 1: int a[n]; a[0] = kind; return a[0];
	}
}

int byGoto(int n) {
	goto inside;
	{
	inside:;
		int a[n];
		a[0] = n;
		n = a[0];
	}
	return n;
}

int main(void) { return byCase(1, 1000) != 1 || byCase(3, 1000) != 2 || byGoto(5) != 5; }
