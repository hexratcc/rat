// expect: 15
// A tentative unsized array with no later size gets one element, C11 6.9.2p2.
int a[];
int m[][3];

int main(void) {
	a[0] = 5;
	m[0][2] = 10;
	return a[0] + m[0][2];
}
