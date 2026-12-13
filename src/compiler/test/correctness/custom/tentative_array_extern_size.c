// expect: 0
// A tentative unsized array takes the bound of an extern declaration, also one at block scope.
void set(void) {
	extern int a[4];
	for(int i = 0; i < 4; i++)
		a[i] = i + 1;
}
int a[];
int g[4]; // sits after a, a short a overlaps it
int b[];
extern int b[4];

int main(void) {
	set();
	g[0] = 100;
	b[3] = 4;
	return a[1] + a[2] + a[3] + b[3] - 13 + (int)sizeof b - 16;
}
