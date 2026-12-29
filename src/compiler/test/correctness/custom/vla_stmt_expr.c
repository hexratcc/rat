// expect: 0
// A VLA in a statement expression is freed when the expression ends, the result stays valid.

struct Row {
	int cells[9];
};

int overwrite(int n) {
	volatile int stack[n];
	for(int i = 0; i < n; i++) stack[i] = 99;
	return 8;
}

int main(void) {
	int n = 1000;
	int sum = 0;
	for(int i = 0; i < 10000; i++)
		sum += ({ struct Row a[n]; a[0].cells[8] = i & 1; a[0]; }).cells[overwrite(n * 9)];
	return sum != 5000;
}
