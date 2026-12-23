// the latch gets a copy of the loop test, x = y of the jump-only join still applies there
__attribute__((noinline)) long sink(long v) { return v; }

__attribute__((noinline)) long work(const long* a, long n) {
	long i = 0;
	long x = n;
	while(a[i] != 0) {
		long y = a[i];
		if(y & 1) {
			sink(y);
			i += 1;
		} else {
			sink(1);
			i += 2;
		}
		x = y;
	}
	return i + n;
}

int main(void) {
	long a[] = {1, 5, 0};
	return work(a, 99) != 101;
}
