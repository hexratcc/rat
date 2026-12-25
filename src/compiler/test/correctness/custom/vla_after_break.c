// expect: 0
// Nothing after a break runs, neither the bound of a VLA nor the loop after it.

int calls;

int size(void) { return ++calls; }

int stop(int n) {
	while(n) {
		break;
		int a[({ while(n); size(); })];
		while(1) n++;
	}
	return n;
}

int main(void) { return stop(3) != 3 || calls; }
