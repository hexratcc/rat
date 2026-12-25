// expect: 0
// every object gets the alignment of its type, not only that of an _Alignas on it
#include <stdarg.h>
#define NI __attribute__((noinline))

typedef struct {
	_Alignas(64) int v[2];
} Line;

char pad0 = 1;
Line global = {{1}};
char pad1 = 1;
Line* global_literal = &(Line){{1}};

NI int off(const void* p) { return (unsigned long)p % 64 != 0; }
NI Line make(int v) { return (Line){{v, v}}; }

NI int check(int n, ...) {
	Line local = {{1}}, vla[n];
	Line *one = &(Line){{1}}, *two = (Line[]){{{1}}, {{1}}};
	va_list ap;
	va_start(ap, n);
	vla[n - 1].v[0] = 1;
	int bad = off(&local) | off(vla) << 1 | off(one) << 2 | off(two) << 3;
	bad |= off(make(n).v) << 4 | off(va_arg(ap, Line).v) << 5;
	va_end(ap);
	int sum = local.v[0] + vla[n - 1].v[0] + one->v[0] + two[1].v[0] + make(n).v[1];
	return bad | (sum != 4 + n) << 6;
}

int main(void) {
	int bad = off(&global) | off(global_literal);
	// each round moves the frame of check by 16 more
	for(int n = 1; n <= 64; n += 16) {
		volatile char shift[n];
		shift[n - 1] = 0;
		bad |= check(n, make(1)) << 1;
	}
	return bad;
}
