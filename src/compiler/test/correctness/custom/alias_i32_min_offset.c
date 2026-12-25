// expect: 2
// x + INT_MIN + -1 must not fold to a wrapped nsw constant
char a[8];

int store(char* p, int x) {
	int min = 0x80000000;
	p[x + min + -1] = 1;
	p[(long)x + min - 1] = 2;
	return p[x + min + -1];
}

int main(void) { return store(a + 0x80000000, 5); }
