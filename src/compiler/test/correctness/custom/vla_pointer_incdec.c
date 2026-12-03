// expect: 12
// ++ and -- on a pointer to a VLA step by the runtime row size.
int main(void) {
	int n = 3;
	int a[4][n];
	int (*p)[n] = a;
	p++;
	++p;
	p--;
	return (int)((char*)p - (char*)a);
}
