// expect: 23
// One braced complex value is the whole value.
int main(void) {
	_Complex double c = 2.0 + 3.0i;
	_Complex double d = { c };
	return (int)__real__ d * 10 + (int)__imag__ d;
}
