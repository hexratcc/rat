// expect: 0
// the x86-64 psABI aligns arrays of 16 bytes or more to 16

int main(void) {
	char pad;
	char x[16];
	volatile char* vp = &pad;
	*vp = 0;
	return (int)((unsigned long)x % 16);
}
