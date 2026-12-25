// expect: 0
// the division by zero must stay below the call that exits
#include <stdlib.h>

volatile int zero;

int main(void) {
	int b = zero, s = 0;
	do {
		exit(0);
		s += 7 / b;
	} while(s);
	return s;
}
