// expect: 100
// A 1-D VLA (C99 6.7.5.2) is allocated with stackalloc, sizeof yields its runtime byte count.
int main(void) {
	int n = 5;
	int a[n];
	int i = 0;
	while (i < n) {
		a[i] = i * 10;
		i = i + 1;
	}
	int sum = 0;
	i = 0;
	while (i < n) {
		sum = sum + a[i];
		i = i + 1;
	}
	if (sizeof(a) != (unsigned long)n * sizeof(int))
		return 1;
	return sum;
}
