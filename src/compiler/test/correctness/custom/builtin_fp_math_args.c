// expect: 0
// the args convert to the builtin's own type, a float is not promoted

volatile float negz = -0.0f;
volatile long double negzl = -0.0L;
volatile int four = 4;

int main(void) {
	if(__builtin_copysignf(1.0f, negz) != -1.0f)
		return 1;
	if(__builtin_fabsf(negz - 2.0f) != 2.0f)
		return 2;
	if(__builtin_sqrtf(negz + 4.0f) != 2.0f)
		return 3;
	if(__builtin_sqrt(four) != 2.0)
		return 4;
	if(__builtin_copysignl(1.0L, negzl) != -1.0L)
		return 5;
	if(__builtin_fabsl(negzl - 2.0L) != 2.0L)
		return 6;
	if(__builtin_sqrtl(negzl + 4.0L) != 2.0L)
		return 7;
	return 0;
}
