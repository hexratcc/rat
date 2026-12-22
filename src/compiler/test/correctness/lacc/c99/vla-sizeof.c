// expect: 19
// output:
//| 880, 336, 4368, 56
int printf(const char *, ...);

int main(void) {
	int n = 42, m = 13;
	return printf("%lu, %lu, %lu, %lu\n",
		sizeof(long double [n + m]),
		sizeof(float *[n]),
		sizeof(long [n][m]),
		sizeof(int [n > 10 ? m + 1 : n]));
}
