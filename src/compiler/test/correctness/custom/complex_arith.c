// expect: 42
// Complex multiplication (C99 6.5.5), (1+2i)*(3+4i) = -5 + 10i.
int main(void) {
	double _Complex a, b;
	__real__ a = 1.0;
	__imag__ a = 2.0;
	__real__ b = 3.0;
	__imag__ b = 4.0;
	double _Complex p = a * b; // (-5) + 10i
	int re = (int)__real__ p;  // -5
	int im = (int)__imag__ p;  // 10
	return (re + 5) * 100 + im * 4 + 2; // 0 + 40 + 2 = 42
}
