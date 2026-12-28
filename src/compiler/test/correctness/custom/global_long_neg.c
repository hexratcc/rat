// expect: -3
// expect-windows: 1
// A long global with an initializer above INT_MAX.
long big = 5000000004;
int neg = -7;

int main(void) {
	return (int)(big % 100) + neg;
}
