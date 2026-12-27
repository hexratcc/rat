// expect: 42
// DFE keeps a static function whose address is taken, even with no direct caller
static int identity(int x) { return x; }
int main(void) {
	int (*fp)(int) = identity;
	return fp(42);
}
