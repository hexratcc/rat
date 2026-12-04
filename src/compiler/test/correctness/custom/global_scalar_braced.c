// expect: 430
// A global or static scalar may sit in one brace level, empty braces give zero.
int gz = {};
int g3 = { 3 };
int main(void) {
	static int s = {};
	static int t = { 4 };
	return gz + g3 * 10 + s + t * 100;
}
