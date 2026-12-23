// expect: 0
#include <setjmp.h>
static jmp_buf env;
static int thrower(void)
{
    longjmp(env, 7);
    return 0;
}
static int h(void)
{
    int r = setjmp(env);
    if (r)
        return r + 100;
    return thrower();
}
int main(void) { return h() != 107; }
