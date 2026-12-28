// expect: 0
#include "test.h"

// C99 6.7.8p22, the largest initialized index sets the size of an unsized array.
// This also holds for a compound literal at file scope, so [5] gives 6 elements.

int *p = (int[]){ [5] = 42 };

// a positional element, then a designator, index 4 gives 5 elements
int *q = (int[]){ 7, [4] = 9 };

int main() {
	// a declared array with the same designator also gets 6 elements
	int a[] = { [5] = 42 };
	ASSERT(6, (int)(sizeof a / sizeof a[0]));

	ASSERT(42, p[5]);
	ASSERT(0, p[0]);

	ASSERT(7, q[0]);
	ASSERT(9, q[4]);
	ASSERT(0, q[1]);

	printf("OK\n");
	return 0;
}
