// expect: 0
// g returns inside the scope of a, so only its epilogue frees a. Inlined, the caller must free it.
static int g(int n) {
	int a[n];
	a[0] = n;
	a[n - 1] = 1;
	return a[0] + a[n - 1];
}

int main(void) {
	int s = 0;
	for(int i = 0; i < 100000; i++)
		s += g(1000);
	return s != 100100000;
}
