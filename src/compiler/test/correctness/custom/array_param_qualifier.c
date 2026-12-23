// expect: 0
// the qualifiers in the brackets go on the adjusted pointer
int f(int c[const 2], int v[volatile], int s[static const 1], int m[const 2][3]) {
	int bad = _Generic(&c, int *const *: 0, default: 1);
	bad += _Generic(&v, int *volatile *: 0, default: 2);
	bad += _Generic(&s, int *const *: 0, default: 4);
	bad += _Generic(&m, int(*const *)[3]: 0, default: 8);
	return bad;
}
int main(void) {
	int x[2][3] = {0};
	return f(x[0], x[0], x[0], x);
}
