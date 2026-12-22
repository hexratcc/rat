// expect: 0
#include <setjmp.h>
static jmp_buf env;
static int depth;
static void deep(int n)
{
    if (n == 0)
        longjmp(env, 7);
    depth++;
    deep(n - 1);
}
int main(void)
{
    int r = setjmp(env);
    if (r == 0) {
        deep(5);
        return 1;
    }
    if (r != 7 || depth != 5)
        return 2;
    if (setjmp(env) == 0)
        longjmp(env, 0);
    return 0;
}
