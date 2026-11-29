// expect: 0
__attribute__((noinline)) void f(int *restrict p, int *restrict c, int *restrict d, int *restrict idx,
								 volatile int *v) {
	c[0] = 1;
	int j = idx[0];
	int a0 = *(p - j);
	int a1 = *(p - j + 1);
	c[5] = 2;
	*v = 0;
	d[0] = a0;
	d[1] = a1;
}

int main(void) {
	int p[8] = {10, 11, 12, 13, 14, 15, 16, 17}, c[8] = {0}, d[2] = {0}, idx[1] = {-3};
	volatile int v;
	f(p, c, d, idx, &v);
	return d[0] != 13 || d[1] != 14 || c[0] != 1 || c[5] != 2;
}
