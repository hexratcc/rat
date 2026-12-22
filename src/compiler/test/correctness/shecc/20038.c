// expect: 0
typedef int fnty(void);
struct holder { int (**slots)(void); };
int one(void) { return 1; }
int (**s)(void) = (fnty **) 4;
fnty **p = (fnty **) 16;
struct holder g = { (fnty **) 12 };
int (**t[2])(void) = { (fnty **) 8, 0 };
int (*f)(void) = (fnty *) one;
int (*z)(void) = (fnty *) 0;
int main(void)
{
    static int (**ls)(void) = (fnty **) 8;
    if (s != (int (**)(void)) 4 || p != (int (**)(void)) 16) return 1;
    if (g.slots != (int (**)(void)) 12 || t[0] != (fnty **) 8 || t[1]) return 2;
    if (ls != (int (**)(void)) 8 || f() != 1 || z) return 3;
    return 0;
}
