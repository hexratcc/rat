// expect: 44
// The allocation and the subscripts of a[n][n] scale by the runtime row stride n * sizeof(int)
// (C99 6.7.5.2).
int main(void) {
	int n = 4;
	int a[n][n];
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			a[i][j] = i * n + j;
	int s = 0;
	for (int i = 0; i < n; i++)
		s += a[i][i]; // diagonal: 0 + 5 + 10 + 15 = 30
	return s + a[3][2]; // 30 + 14 = 44
}
