// expect: 0
typedef int (*callback_t)(void);
typedef int function_t(void);
int one(void) { return 1; }
int main(void)
{
    callback_t table[2] = { one, one };
    callback_t *p = table, *n = 0;
    int (**q)(void) = table;
    callback_t c = (callback_t) one;
    function_t *g = (function_t *) one;
    if (p == (callback_t *) 16 || p != (callback_t *) table) return 1;
    if (q != (int (**)(void)) table || p != q || n != (callback_t *) 0) return 2;
    if ((*(callback_t *) table)() != 1 || c() != 1 || g() != 1) return 3;
    return c != one || g != (callback_t) one;
}
