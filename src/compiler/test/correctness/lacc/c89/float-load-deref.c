// expect: 9
// output:
//| 4.000000
int printf(const char *, ...);

int main(void) {
	int foo = 4;
	int *bar = &foo;
	float f = *bar;

	return printf("%f\n", f);
}
