// expect: 120
// sizeof evaluates its operand only when its type is a VLA
int main(void) {
	int n = 3, calls = 0;
	int a[n];
	int fixed = sizeof((calls++, a));
	int vla = sizeof *((calls++, &a));
	return calls * 100 + vla + fixed;
}
