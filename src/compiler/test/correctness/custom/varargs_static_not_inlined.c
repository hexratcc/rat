// expect: 0
// a variadic callee is not inlined, its va_start would read the caller's register save area
#include <stdarg.h>

// gp_offset is 8 past one named int
static unsigned firstGpOffset(int named, ...) {
	va_list ap;
	va_start(ap, named);
	unsigned offset = *(unsigned*)ap;
	va_end(ap);
	return offset;
}

int main(void) {
	return firstGpOffset(1) != 8;
}
