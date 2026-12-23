// expect: 64
// output:
//| (*a)[15] = 16
//| (*a)[14] = 15
//| (*a)[13] = 14
//| (*a)[12] = 13
//| (*a)[11] = 12
//| (*a)[10] = 11
//| (*a)[9] = 10
//| (*a)[8] = 9
//| (*a)[7] = 8
//| (*a)[6] = 7
//| (*a)[5] = 6
//| (*a)[4] = 5
//| (*a)[3] = 4
//| (*a)[2] = 3
//| (*a)[1] = 2
//| (*a)[0] = 1
int printf(const char *, ...);

int bar(int n) {
	int a[1][n];
	int i = 0, foo(int n, int (*a)[n]);

	for (i = 0; i < n; ++i) {
		a[0][i] = i + 1;
	}

	return foo(n, a);
}

int foo(int n, int a[][n]) {
	while (n--) {
		printf("(*a)[%d] = %d\n", n, a[0][n]);
	}

	return sizeof(*a);
}

int main(void) {
	return bar(16);
}
