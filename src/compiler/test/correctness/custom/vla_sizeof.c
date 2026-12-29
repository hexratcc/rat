// expect: 1
// sizeof of a VLA type name is computed at run time and evaluates its size expressions, side
// effects included (C99 6.5.3.4p2).
int calls = 0;

int f(void) {
	calls++;
	return 5;
}

int main(void) {
	int n = 3;
	unsigned long a = sizeof(int[n]);
	// f() runs, calls becomes 1
	unsigned long b = sizeof(int[f()]);
	// f() runs again, calls becomes 2
	unsigned long c = sizeof(int[n][f()]);
	unsigned long si = sizeof(int);
	// a/si = 3, b/si = 5, c/si = 15, calls = 2.
	return (a == 3 * si) && (b == 5 * si) && (c == 15 * si) && (calls == 2);
}
