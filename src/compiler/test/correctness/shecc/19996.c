// expect: 0
typedef int (*callback_t)(void);
struct holder { int (**slots)(void); int n; };
int five(void) { return 5; }
int (*fs[2])(void) = { five, five };
int (**s)(void) = (int (**)(void)) 4;
int (***r)(void) = (int (***)(void)) 20;
int (**q)(void) = (int (**)(void)) fs;
callback_t *p = (callback_t *) 16;
callback_t *pa = (int (**)(void)) 24;
struct holder g = { (int (**)(void)) 12, 3 };
int (**t[2])(void) = { (int (**)(void)) 4, 0 };
int main(void)
{
    static int (**ls)(void) = (int (**)(void)) 8;
    static struct holder lg = { (int (**)(void)) 28, 1 };
    if (s != (int (**)(void)) 4 || r != (int (***)(void)) 20) return 1;
    if ((*q[1])() != 5 || (void *) p != (void *) 16 || (void *) pa != (void *) 24)
        return 2;
    if (g.slots != (int (**)(void)) 12 || g.n != 3) return 3;
    if (t[0] != (int (**)(void)) 4 || t[1] != 0) return 4;
    if (ls != (int (**)(void)) 8 || lg.slots != (int (**)(void)) 28) return 5;
    return 0;
}
