// expect: 0
// output:
//| main
//| handler
// glibc keeps atexit in libc_nonshared.a, not in libc.so.6
#include <stdio.h>
#include <stdlib.h>

static void handler(void) { puts("handler"); }

int main(void) {
	atexit(handler);
	puts("main");
	return 0;
}
