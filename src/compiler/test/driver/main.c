#include <stdio.h>

int helper(int x);

int main(void) {
	printf("sum %d\n", helper(40));
	return helper(5);
}
