// expect: 0

#include <stdlib.h>

int main(void) {
	volatile int num = -7;
	div_t d = div(num, 2);
	if (d.quot != -3 || d.rem != -1)
		return 1;
	ldiv_t ld = ldiv(-7000000000L, 3);
	if (ld.quot != -2333333333L || ld.rem != -1)
		return 2;
	lldiv_t lld = lldiv(9000000000000000007LL, 10);
	if (lld.quot != 900000000000000000LL || lld.rem != 7)
		return 3;
	return 0;
}
