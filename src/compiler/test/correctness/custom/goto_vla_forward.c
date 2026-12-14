// expect: 0
// A forward goto out of a VLA block hands its storage back.

volatile int n = 4000;
void *volatile sink;

int main(void) {
	unsigned long first = 0;
	int i;
	for(i = 0; i < 4; i++) {
		// a block the goto path may skip, its stack save is no restore target
		if(i & 1) {
			char a[n];
			sink = a;
		}
		{
			char v[n];
			sink = v;
			if(i == 0)
				first = (unsigned long)v;
			else if((unsigned long)v != first)
				return 1;
			goto next;
		}
	next:;
	}
	return 0;
}
