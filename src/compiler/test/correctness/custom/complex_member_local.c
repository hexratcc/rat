// expect: 52321
// A complex member of a local aggregate stores the complex value.
struct C { _Complex double cd; int k; };
int main(void) {
	_Complex double a = 1.0 + 2.0i;
	struct C s = { a, 5 };
	_Complex double arr[2] = { 3.0, a };
	return (int)__real__ s.cd + (int)__imag__ s.cd * 10 + (int)__real__ arr[0] * 100 + (int)__imag__ arr[1] * 1000 + s.k * 10000;
}
