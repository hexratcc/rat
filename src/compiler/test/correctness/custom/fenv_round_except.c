// expect: 0
// skip-target: windows

#include <fenv.h>
#include <stddef.h>

#pragma STDC FENV_ACCESS ON

int main(void) {
	if (sizeof(fenv_t) != 32 || offsetof(fenv_t, __mxcsr) != 28) // glibc layout
		return 1;
	volatile double one = 1, three = 3, zero = 0;
	if (fesetround(FE_DOWNWARD) != 0 || fegetround() != FE_DOWNWARD)
		return 2;
	volatile double down = one / three;
	fesetround(FE_UPWARD);
	volatile double up = one / three;
	fesetround(FE_TONEAREST);
	if (!(down < up))
		return 3;
	feclearexcept(FE_ALL_EXCEPT);
	volatile double inf = one / zero;
	if (inf != inf || fetestexcept(FE_ALL_EXCEPT) != FE_DIVBYZERO)
		return 4;
	fexcept_t saved;
	fegetexceptflag(&saved, FE_ALL_EXCEPT);
	feclearexcept(FE_ALL_EXCEPT);
	fesetexceptflag(&saved, FE_ALL_EXCEPT);
	if (fetestexcept(FE_DIVBYZERO) != FE_DIVBYZERO)
		return 5;
	fenv_t env;
	if (fegetenv(&env) != 0 || (env.__mxcsr & 0x1f80) != 0x1f80)
		return 6;
	fesetround(FE_TOWARDZERO);
	fesetenv(&env);
	if (fegetround() != FE_TONEAREST)
		return 7;
	fesetenv(FE_DFL_ENV);
	if (fetestexcept(FE_ALL_EXCEPT) != 0)
		return 8;
	return 0;
}
