// expect: 0
int inc(int x) { return x + 1; }
int dec(int x) { return x - 1; }
char *name(void) { return "ab"; }
int (*f)(int) = inc;
int (**s)(int) = &f;
int (***t)(int) = &s;
char *(*nf)(void) = name;
char *(**ns)(void) = &nf;
char *(***nt)(void) = &ns;
int call3(int (***p)(int), int v) { return (**p)(v); }
int (***get3(void))(int) { return t; }
int main(void)
{
    int (*g)(int) = dec;
    int (**gs)(int) = &g;
    int (***lt)(int) = &s;
    int (****u)(int) = &lt;
    int r = 0;
    r |= (**t)(1) != 2;
    r |= (***u)(3) != 4;
    r |= (*nf)()[1] != 'b' || (*ns)()[0] != 'a' || (**nt)()[1] != 'b';
    r |= call3(t, 5) != 6;
    r |= (**get3())(6) != 7;
    *lt = gs;
    r |= (**lt)(5) != 4;
    **lt = inc;
    r |= g(1) != 2;
    ***u = dec;
    r |= g(1) != 0;
    r |= **t != dec;
    return r;
}
