// expect: 71
// output:
//| 17494384337363017571, 68671276733, 68671276733, 4294967295, 4294967295
int printf(const char *, ...);

int main(void) {
	return printf("%lu, %ld, %ld, %u, %ld\n",
		0xF2C889DD98AE1F63,
		0xFFD2086BDu,
		0xFFD2086BD,
		0xFFFFFFFF,
		4294967295);
}
