// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
int (*f)(int) = inc;
int (*const cf)(int) = dec;
int main(void)
{
    int (*g)(int) = dec;
    int (*const *p)(int) = &f;
    int (*const **pp)(int) = &p;
    int (**const *q)(int);
    int (**m)(int) = &g;
    int (* volatile *vp)(int) = &g;
    int r = (*p)(1) != 2 || (**pp)(2) != 3;
    p = &cf;
    r |= (*p)(5) != 4 || (**pp)(5) != 4;
    q = &m;
    **q = inc;
    r |= g(1) != 2;
    *vp = dec;
    r |= g(1) != 0 || (*vp)(3) != 2;
    return r;
}
