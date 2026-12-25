// expect: 0
// A VLA in the first clause of a for goes away with the loop.

int main(void) {
	int n = 1000;
	int sum = 0;
	for(int round = 0; round < 100000; round++)
		for(int i = 0, a[n]; i < 2; i++) {
			a[i] = i;
			sum += a[i];
			if(round & 1) break;
		}
	return sum != 50000;
}
