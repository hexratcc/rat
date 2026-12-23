// expect: 0
// a VLA bound is fixed at its declaration, a parameter's at function entry
static int paramRowBytes(int n, int a[][n]) {
	n = 1;
	return sizeof *a;
}

int main(void) {
	int n = 3;
	int a[n];
	int (*p)[n] = &a;
	static int (*s)[n];
	n = 8;
	if(sizeof *(&a) != 3 * sizeof(int) || sizeof *p != 3 * sizeof(int) || sizeof *s != 3 * sizeof(int))
		return 1;
	if((char *)(&a + 1) - (char *)a != 3 * sizeof(int) || (&a + 1) - &a != 1)
		return 2;
	int b[1][16];
	return paramRowBytes(16, b) != 16 * sizeof(int);
}
