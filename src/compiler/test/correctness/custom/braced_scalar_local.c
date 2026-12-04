// expect: 103
// A local scalar may sit in one brace level.
int main(void) {
	int s = { 5 };
	const char* p = { "abc" };
	int z = {};
	return s + p[1] + z;
}
