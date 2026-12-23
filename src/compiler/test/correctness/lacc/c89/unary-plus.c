// expect: 13
// output:
//| -0.000000, 4
int printf(const char *, ...);

float g;
long h = 18446744073709551615UL;
char c = 'H';

int main(void) {
	g = +(0 * (float) h);
	return printf("%f, %lu\n", g, sizeof(+c));
}
