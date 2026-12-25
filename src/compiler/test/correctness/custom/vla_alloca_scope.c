// expect: 0
// An alloca keeps the VLAs in scope at it, the others are still freed.

int* fill(int* p, int n, int value) {
	for(int i = 0; i < n; i++) p[i] = value;
	return p;
}

int freed(int n) {
	int* kept = fill(__builtin_alloca(64), 16, 7);
	for(int i = 0; i < 100000; i++) {
		int a[n];
		a[0] = i;
	}
	return kept[15];
}

// the continue leaves a, which stays, and b, which is freed
int freedInner(int n) {
	int* kept = 0;
	for(int i = 0; i < 10000; i++) {
		int a[n / 1000];
		if(!kept) kept = fill(__builtin_alloca(64), 16, 7);
		{
			int b[n];
			b[0] = a[0] = i;
			continue;
		}
	}
	return kept[15];
}

// the alloca comes after the goto in the text but runs before it
int keptByGoto(int n) {
	int* kept = 0;
	{
		int a[n];
		for(a[0] = 0;; a[0]++) {
			if(a[0] == 3) goto out;
			kept = fill(__builtin_alloca(64), 16, 7);
		}
	}
out:;
	int b[3 * n];
	fill(b, 3 * n, 1);
	return kept[15];
}

int keptByBreak(int n) {
	int* kept = 0;
	for(int i = 0; i < 2; i++) {
		for(;;) {
			int a[n];
			fill(a, n, 1);
			break;
		}
		if(!kept) kept = fill(__builtin_alloca(64), 16, 7);
	}
	int last[n]; // the save of this scope can be older than the alloca
	fill(last, n, 1);
	return kept[15];
}

int main(void) {
	if(freed(1000) != 7) return 1;
	if(freedInner(1000) != 7) return 2;
	if(keptByGoto(1000) != 7) return 3;
	if(keptByBreak(1000) != 7) return 4;
	return 0;
}
