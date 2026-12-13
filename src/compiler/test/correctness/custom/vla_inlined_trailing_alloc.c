// expect: 12
// The inlined a is allocated after the inlined restore of t, the caller restore of b reads that same
// memory state and has a lower id.
static int g(int n) {
	{
		int t[n];
		t[0] = 1;
	}
	int a[n];
	return (unsigned long)a % sizeof(int) == 0;
}
int main(void) {
	int n = 4;
	int r, k;
	{
		int b[n];
		b[0] = 2;
		r = g(n);
		k = b[0];
	}
	return r * 10 + k;
}
