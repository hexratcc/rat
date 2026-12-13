// expect: 0
// An alloca lives until the function returns. Inlined, the caller must free it on both returns.
static int g(int n) {
	char* p = __builtin_alloca(n);
	p[0] = 1;
	p[n - 1] = 2;
	if(n & 1)
		return p[0];
	return p[0] + p[n - 1];
}

int main(void) {
	int s = 0;
	for(int i = 0; i < 100000; i++)
		s += g(4000 + (i & 1));
	return s != 200000;
}
