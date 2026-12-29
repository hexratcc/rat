// a local whose address only reaches inlined code lives in registers at -O1, gdb still prints it
static void bump(int* p, int v) { *p += v; }

__attribute__((noinline)) int use(int v) { return v + 1; }

__attribute__((noinline)) int work(int a) {
	int x = a;
	bump(&x, 3);
	int r = use(x);
	bump(&x, r);
	return use(x) + x;
}

// no load reads x, its stores still say what it holds
static void put(int* p, int v) { *p = v; }

__attribute__((noinline)) int stored(int a, int b) {
	int x;
	put(&x, a * b);
	int r = use(a);
	return r + use(a * b);
}

// x is the same past both arms of each branch, it still prints there
__attribute__((noinline)) int branchy(int a, int c) {
	int x = a;
	bump(&x, 3);
	if(c) use(1);
	if(c > 1) use(2);
	return use(x) + x;
}

int main(int argc, char** argv) { return work(7) + stored(7, 2) + branchy(7, argc) - 87; }
