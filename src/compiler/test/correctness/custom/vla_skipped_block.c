// expect: 0
// A VLA that did not run leaves no stack level behind for a later jump.

int run(int taken, int n) {
	int sum = 0;
	if(taken) {
		int a[n];
		a[0] = taken;
		sum = a[0];
	}
	for(int i = 0; i < 9; i++) {
		int b[n];
		b[0] = i;
		sum += b[0];
		if(i & 1) continue;
		if(i == 6) break;
	}
	return sum;
}

int main(void) { return run(0, 1000) != 21; }
