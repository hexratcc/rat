// expect: 0
// the load after the loop must not reuse the hoisted load in the if, its branch dies once f is
// inlined with c == 0

int g = 2;

static int f(int c) {
	int x = 0;
	for(int i = 0; i < 3; i++)
		if(c)
			x += g;
	return x + g;
}

int main(void) { return f(0) != 2; }
