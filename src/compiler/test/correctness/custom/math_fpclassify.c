// expect: 0
// skip-target: windows

#include <float.h>
#include <math.h>

int main(void) {
	volatile float f = FLT_MIN / 4;
	volatile double d = -DBL_MIN;
	volatile long double ld = LDBL_MIN / 4;
	if (fpclassify(f) != FP_SUBNORMAL || fpclassify(f * 0) != FP_ZERO)
		return 1;
	if (fpclassify(d) != FP_NORMAL || fpclassify(d / 2) != FP_SUBNORMAL)
		return 2;
	if (fpclassify(ld) != FP_SUBNORMAL || fpclassify(ld * 4) != FP_NORMAL)
		return 3;
	if (fpclassify(f / 0) != FP_INFINITE || fpclassify(d - d + NAN) != FP_NAN)
		return 4;
	int calls = 0;
	if (fpclassify(++calls ? ld : ld) != FP_SUBNORMAL || calls != 1)
		return 5;
	if (!isnormal(d) || isnormal(f) || isnormal(ld / 0))
		return 6;
	if (!signbit(d) || signbit(f) || !signbit(-ld) || !signbit(-0.0f))
		return 7;
	return 0;
}
