// expect: 0
#include <setjmp.h>
static jmp_buf outer, inner;
static int order;
static int level2(void)
{
    if (setjmp(inner) == 0)
        longjmp(inner, 3);
    order = order * 10 + 2;
    longjmp(outer, 9);
    return 0;
}
int main(void)
{
    volatile int seen = 0;
    int r = setjmp(outer);
    if (r == 0) {
        order = 1;
        level2();
        return 1;
    }
    seen = r;
    return order == 12 && seen == 9 ? 0 : 2;
}
