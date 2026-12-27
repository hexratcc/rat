// expect: 63
// DFE removes a static function after its only call is inlined
static int triple(int a) { return a * 3; }
static int also_unused(int a) { return a + 100; }
int main(void) {
	return triple(21);
}
