// expect: 3
// _Noreturn and noreturn from <stdnoreturn.h> are function specifiers in any order
#include <setjmp.h>
#include <stdnoreturn.h>

static jmp_buf env;

_Noreturn static void jump(int v);
static _Noreturn _Noreturn void jump(int v) { longjmp(env, v); }
void noreturn leave(void) { jump(2); }

int main(void) {
	noreturn void leave(void);
	volatile int sum = 0;
	int v = setjmp(env);
	sum += v;
	if(v == 0)
		jump(1);
	if(v == 1)
		leave();
	return sum;
}
