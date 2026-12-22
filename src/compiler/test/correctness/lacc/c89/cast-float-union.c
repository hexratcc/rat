// expect: 20
// output:
//| 549754765312.000000
int printf(const char *, ...);

union {
	long i;
	float f;
} wat;

int main(void) {
	wat.i = 0x7FFFEFFEEF;
	wat.f = (float) wat.i;
	return printf("%f\n", wat.f);
}
