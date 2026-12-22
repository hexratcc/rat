// expect: 46
// output:
//| -7116886904016191872, 7116886904016191871, -1
int printf(const char *, ...);

char f = -1L;
long g = 0x9D3BBD11537C3E80L;

int main(void) {
	return printf("%ld, %ld, %ld\n",
		(g & f),
		(g ^ f),
		(g | f));
}
