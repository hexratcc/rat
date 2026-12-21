// expect: 0
// a local array of complex values gets a frame slot of its full size
__attribute__((noinline)) void touch(volatile double* p) { p[0] += 1; }

__attribute__((noinline)) int run(void) {
	volatile double before[4] = {1, 2, 3, 4};
	_Complex double arr[2] = {5.0, 6.0};
	touch(before);
	if(__real__ arr[0] != 5.0 || __real__ arr[1] != 6.0 || __imag__ arr[1] != 0.0) return 1;
	double sum = 0;
	for(int i = 0; i < 4; i++) sum += before[i];
	return sum != 11.0;
}

int main(void) { return run(); }
